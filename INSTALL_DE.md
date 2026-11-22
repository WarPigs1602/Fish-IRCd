# Fish-IRCd installieren

Fish-IRCd ist ein aktiv entwickelter IRC-Server auf Basis von Undernets
ircu2. Diese Anleitung beschreibt das Kompilieren und Installieren aus einem
Source-Checkout.

## Voraussetzungen

Benötigt werden CMake 3.21 oder neuer, ein C-Compiler, GNU make, Bison und die
OpenSSL-Entwicklungsdateien für OPER-Passwort-Hashes (auch ohne TLS). Andere
TLS-Backends benötigen zusätzlich ihre jeweiligen Entwicklungsdateien. Unter
Debian oder Ubuntu installieren die folgenden Befehle die Build-Werkzeuge und die
OpenSSL-Entwicklungsdateien:

```sh
sudo apt-get update
sudo apt-get install build-essential cmake bison libssl-dev
```

## Konfigurieren und kompilieren

Konfigurieren Sie im Stammverzeichnis des Repositorys das POSIX-Build mit dem
gewünschten Installationspräfix und TLS-Backend. Kompilieren Sie anschließend
und führen Sie die Unit-Tests aus:

```sh
cmake --preset posix -DCMAKE_INSTALL_PREFIX="$HOME" -DFISH_TLS_BACKEND=OPENSSL
cmake --build --preset posix-release --parallel
ctest --preset posix-release
```

`FISH_TLS_BACKEND` akzeptiert `AUTO`, `NONE`, `OPENSSL`, `GNUTLS` oder
`LIBTLS`. `AUTO` bevorzugt OpenSSL, danach GnuTLS und libtls; ist keines
verfügbar, wird TLS deaktiviert. Installieren Sie vor der Konfiguration die
passenden Entwicklungsdateien.
Weitere Build-Optionen finden Sie mit `cmake -LAH -N build/posix`.

## Installieren und konfigurieren

Installieren Sie den Server und die Beispielkonfiguration:

```sh
cmake --install build/posix
```

Mit den obigen Befehlen wird der Server unter `$HOME/bin/ircd` installiert;
das Datenverzeichnis ist `$HOME/lib`. Die Beispielkonfiguration wird unter
`$HOME/lib/example.conf` abgelegt. Kopieren Sie sie
unter den Namen der Standardkonfigurationsdatei und passen Sie sie an:

```sh
cp "$HOME/lib/example.conf" "$HOME/lib/ircd.conf"
${EDITOR:-vi} "$HOME/lib/ircd.conf"
```

Erzeugen Sie für einen Operator einen Passwort-Hash und tragen Sie den
vollständigen ausgegebenen Wert im Feld `password` des Operator-Blocks ein:

```sh
"$HOME/bin/umkpasswd" -m sha256
# Alternativ: "$HOME/bin/umkpasswd" -m sha512
```

Das Passwort wird interaktiv abgefragt. Verwenden Sie für die OPER-Anmeldung
eine TLS-Verbindung, da der Client dabei das Passwort sendet.

Prüfen Sie die Konfiguration sorgfältig, bevor Sie den Server für ein
Netzwerk erreichbar machen. Legen Sie insbesondere die Serveridentität,
Netzwerkverbindungen, Operator-Zugangsdaten und Pfade zu TLS-Zertifikaten
fest. Die Beispielkonfiguration ist nicht für den produktiven Einsatz
vorgesehen.

Prüfen Sie die Konfiguration und starten Sie den Server anschließend im
Vordergrund:

```sh
"$HOME/bin/ircd" -k -d "$HOME/lib" -f ircd.conf
"$HOME/bin/ircd" -n -d "$HOME/lib" -f ircd.conf
```

Der erste Befehl prüft die Konfiguration und beendet sich danach. Der zweite
startet den Server, ohne ihn vom Terminal zu lösen. Lassen Sie `-n` weg,
damit sich der Server vom Terminal löst.

Für eine systemweite Installation konfigurieren Sie ein passendes Präfix
(zum Beispiel `-DCMAKE_INSTALL_PREFIX=/usr/local`) und installieren Sie den
Server mit den für dieses Präfix erforderlichen Berechtigungen. Mit
`-DFISH_DPATH=dir` lässt sich ein anderes Server-Datenverzeichnis festlegen.
Weitere Hinweise zur
Konfiguration finden Sie in [`doc/example.conf`](doc/example.conf) und in
der Dokumentation unter [`doc/`](doc/).
