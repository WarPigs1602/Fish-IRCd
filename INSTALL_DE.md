# Fish-IRCd installieren

Fish-IRCd ist ein aktiv entwickelter IRC-Server auf Basis von Undernets
ircu2. Diese Anleitung beschreibt das Kompilieren und Installieren aus einem
Source-Checkout. Eine englischsprachige Anleitung speziell für macOS finden Sie
in [`INSTALL_MACOS.md`](INSTALL_MACOS.md).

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
gewünschten TLS-Backend. Das Standardpräfix ist `$HOME`. Kompilieren Sie
anschließend und führen Sie die Unit-Tests aus:

```sh
./configure -DFISH_TLS_BACKEND=OPENSSL
make
make test
```

`FISH_TLS_BACKEND` akzeptiert `AUTO`, `NONE`, `OPENSSL`, `GNUTLS` oder
`LIBTLS`. `AUTO` bevorzugt OpenSSL, danach GnuTLS und libtls; ist keines
verfügbar, wird TLS deaktiviert. Installieren Sie vor der Konfiguration die
passenden Entwicklungsdateien.

Die Wrapper benötigen eine POSIX-Shell und verwenden `build/configure`.
Mit `--prefix=VERZEICHNIS` oder `--prefix VERZEICHNIS` wählen Sie ein anderes
Installationspräfix; weitere Build-Optionen können direkt an `./configure`
übergeben werden. `make check` führt ebenfalls die Tests aus, `make clean`
bereinigt das Build. Bei Multi-Configuration-Generatoren wird Release
verwendet. CMake und die oben genannten Voraussetzungen bleiben erforderlich.
Ein vorhandener Build-Cache behält einkompilierte Pfade: Setzen Sie beim
Ändern des Präfixes `FISH_DPATH` und `FISH_SPATH` mit
`-U FISH_DPATH -U FISH_SPATH` zurück oder legen Sie beide ausdrücklich fest,
und kompilieren Sie erneut.

## Installieren und konfigurieren

Installieren Sie den Server und die Beispielkonfiguration:

```sh
make install
```

Mit den obigen Befehlen wird der Server unter `$HOME/bin/ircd` installiert;
das Datenverzeichnis ist `$HOME/lib`. Die Beispielkonfiguration wird unter
`$HOME/lib/example.conf` abgelegt. Kopieren Sie sie
unter den Namen der Standardkonfigurationsdatei und passen Sie sie an.
Überschreiben Sie dabei keine bestehende Konfiguration, die Sie behalten
möchten:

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
(zum Beispiel `--prefix=/usr/local`) und installieren Sie den
Server mit den für dieses Präfix erforderlichen Berechtigungen. Mit
`-DFISH_DPATH=dir` lässt sich ein anderes Server-Datenverzeichnis festlegen.
Das Präfix muss beim Konfigurieren gesetzt werden; bauen Sie nach Änderungen
neu.
Weitere Hinweise zur
Konfiguration finden Sie in [`doc/example.conf`](doc/example.conf) und in
der Dokumentation unter [`doc/`](doc/).

Ein vorhandener Build-Cache behält frühere Pfade. Um diese einschließlich
eigener Pfadangaben auf die Standardwerte zurückzusetzen, konfigurieren und
kompilieren Sie erneut:

```sh
./configure -U CMAKE_INSTALL_PREFIX -U CMAKE_INSTALL_BINDIR \
  -U CMAKE_INSTALL_LIBDIR -U FISH_DPATH -U FISH_SPATH
make
```
