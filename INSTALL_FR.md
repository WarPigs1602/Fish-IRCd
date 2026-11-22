# Installation de Fish-IRCd

Fish-IRCd est un serveur IRC en développement actif, basé sur ircu2
d'Undernet. Ce guide explique comment le compiler et l'installer depuis une
copie du dépôt source.

## Prérequis

Il vous faut CMake 3.21 ou plus récent, un compilateur C, GNU make, Bison et
les fichiers de développement d'OpenSSL pour le hachage des mots de passe
opérateur (même sans TLS). Les autres backends TLS nécessitent leurs propres
fichiers de développement. Sous Debian ou Ubuntu, installez les outils et les fichiers de
développement d'OpenSSL avec :

```sh
sudo apt-get update
sudo apt-get install build-essential cmake bison libssl-dev
```

## Configuration et compilation

Depuis la racine du dépôt, configurez la compilation POSIX avec le préfixe
d'installation et le backend TLS souhaités, puis compilez et lancez les tests
unitaires :

```sh
cmake --preset posix -DCMAKE_INSTALL_PREFIX="$HOME" -DFISH_TLS_BACKEND=OPENSSL
cmake --build --preset posix-release --parallel
ctest --preset posix-release
```

`FISH_TLS_BACKEND` accepte `AUTO`, `NONE`, `OPENSSL`, `GNUTLS` ou `LIBTLS`.
`AUTO` préfère OpenSSL, puis GnuTLS et libtls ; si aucun n'est disponible,
TLS est désactivé. Installez les fichiers de développement correspondants
avant la configuration. Pour consulter les autres options de compilation,
exécutez `cmake -LAH -N build/posix`.

## Installation et configuration

Installez le serveur et son exemple de configuration :

```sh
cmake --install build/posix
```

Avec les commandes ci-dessus, le serveur est installé dans `$HOME/bin/ircd`
et le répertoire de données est `$HOME/lib`. L'exemple de configuration est
installé dans `$HOME/lib/example.conf`. Copiez-le sous le nom de fichier de
configuration par défaut, puis modifiez-le pour votre serveur :

```sh
cp "$HOME/lib/example.conf" "$HOME/lib/ircd.conf"
${EDITOR:-vi} "$HOME/lib/ircd.conf"
```

Générez un hash de mot de passe opérateur et placez la valeur complète
affichée dans le champ `password` du bloc Operator :

```sh
"$HOME/bin/umkpasswd" -m sha256
# Autre possibilité : "$HOME/bin/umkpasswd" -m sha512
```

Le mot de passe est demandé de façon interactive. Utilisez une connexion TLS
pour OPER, car le client envoie le mot de passe au serveur.

Examinez attentivement la configuration avant d'exposer le serveur à un
réseau. Définissez notamment l'identité du serveur, les liens réseau, les
identifiants des opérateurs et les chemins des certificats TLS. L'exemple
n'est pas prêt pour une utilisation en production.

Vérifiez la configuration, puis démarrez le serveur au premier plan :

```sh
"$HOME/bin/ircd" -k -d "$HOME/lib" -f ircd.conf
"$HOME/bin/ircd" -n -d "$HOME/lib" -f ircd.conf
```

La première commande vérifie la configuration puis se termine. La seconde
exécute le serveur sans le détacher du terminal. Omettez `-n` pour laisser le
serveur se détacher.

Pour une installation système, configurez un préfixe adapté (par exemple
`-DCMAKE_INSTALL_PREFIX=/usr/local`), puis installez le serveur avec les
permissions requises pour ce préfixe. L'option
`-DFISH_DPATH=répertoire` permet de choisir un autre répertoire de données.
Pour plus de détails sur la configuration, consultez
[`doc/example.conf`](doc/example.conf) et la documentation du répertoire
[`doc/`](doc/).
