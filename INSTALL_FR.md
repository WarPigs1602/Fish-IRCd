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
d'installation par défaut `$HOME` et le backend TLS souhaité, puis compilez
et lancez les tests unitaires :

```sh
./configure -DFISH_TLS_BACKEND=OPENSSL
make
make test
```

`FISH_TLS_BACKEND` accepte `AUTO`, `NONE`, `OPENSSL`, `GNUTLS` ou `LIBTLS`.
`AUTO` préfère OpenSSL, puis GnuTLS et libtls ; si aucun n'est disponible,
TLS est désactivé. Installez les fichiers de développement correspondants
avant la configuration.

Les wrappers nécessitent un shell POSIX et utilisent `build/configure`.
Utilisez `--prefix=RÉPERTOIRE` ou `--prefix RÉPERTOIRE` pour choisir un autre
préfixe d'installation et transmettez les autres options de compilation à
`./configure`. `make check` lance également les tests et `make clean` nettoie
la compilation. Les générateurs multiconfiguration utilisent Release. CMake
et les prérequis ci-dessus restent nécessaires. Un cache de compilation existant
conserve les chemins compilés : après modification du préfixe, réinitialisez
`FISH_DPATH` et `FISH_SPATH` avec `-U FISH_DPATH -U FISH_SPATH` ou
définissez-les explicitement, puis recompilez.

## Installation et configuration

Installez le serveur et son exemple de configuration :

```sh
make install
```

Avec les commandes ci-dessus, le serveur est installé dans `$HOME/bin/ircd`
et le répertoire de données est `$HOME/lib`. L'exemple de configuration est
installé dans `$HOME/lib/example.conf`. Copiez-le sous le nom de fichier de
configuration par défaut, puis modifiez-le pour votre serveur. Ne remplacez
pas une configuration existante que vous souhaitez conserver :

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
`--prefix=/usr/local`), puis installez le serveur avec les
permissions requises pour ce préfixe. L'option
`-DFISH_DPATH=répertoire` permet de choisir un autre répertoire de données.
Définissez le préfixe lors de la configuration et recompilez après toute
modification.
Pour plus de détails sur la configuration, consultez
[`doc/example.conf`](doc/example.conf) et la documentation du répertoire
[`doc/`](doc/).

Un cache de compilation existant conserve les anciens chemins. Pour rétablir les
valeurs par défaut, y compris à la place de chemins personnalisés, configurez
et compilez à nouveau :

```sh
./configure -U CMAKE_INSTALL_PREFIX -U CMAKE_INSTALL_BINDIR \
  -U CMAKE_INSTALL_LIBDIR -U FISH_DPATH -U FISH_SPATH
make
```
