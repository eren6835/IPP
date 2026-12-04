# Website: Roboterhand Lernkit

Das ist die Website, auf die der QR-Code in der Box zeigt: Landingpage + Learning Journey mit allen Leveln.
Sie ist eine **statische Seite ohne Build-Schritt**. GitHub Pages liefert sie direkt aus.

## Wo ändere ich was?

| Ich will … | Datei |
|---|---|
| den Text eines Levels ändern | `inhalte/level-X.md` |
| ein Level hinzufügen, umbenennen, umsortieren oder als Vorschlag markieren | `inhalte/levels.json` |
| Texte der Startseite (Begrüßung, Box-Inhalt, Sicherheit, FAQ) ändern | `index.html` |
| Farben, Schriften, Abstände ändern | `assets/style.css` (oben die Variablen) |
| Bilder hinzufügen | in `assets/img/` ablegen, im Markdown `![Beschreibung](assets/img/datei.jpg)` |

`assets/app.js` muss man normalerweise nicht anfassen.

## Einfach im Browser bearbeiten (ohne Installation)

1. Auf GitHub die Datei öffnen, z. B. `website/inhalte/level-1.md`
2. Rechts oben auf den Stift ✏️ klicken
3. Ändern, unten „Commit changes“. Nach ca. 1 Minute ist die Seite aktualisiert.

Bei größeren Änderungen lieber einen eigenen Branch + Pull Request anlegen, damit jemand drüberschauen kann.

## Schreibregeln für die Level-Dateien (Markdown)

```markdown
## Überschrift eines Abschnitts

- [ ] Ein Schritt mit Häkchen (wird gespeichert und zählt für den Fortschritt)

> [!TIP]
> Tipp-Box (grün)

> [!NOTE]
> Info-Box (blau)

> [!WARNING]
> Warn-Box (orange)

> [!VORSCHLAG]
> Lila gestrichelte Box: Idee, die noch nicht im Team abgestimmt ist

Link auf einen Sketch: [`01_ServoTest`](../sketches/01_ServoTest/01_ServoTest.ino)

<details><summary>Aufklappbare Lösung</summary>

Text, der erst nach dem Klick erscheint.

</details>
```

Die erste Zeile `# Titel` jeder Datei wird nicht angezeigt (der Titel kommt aus `levels.json`).

## Lokal anschauen

Weil die Seite die Markdown-Dateien nachlädt, reicht Doppelklick auf `index.html` nicht. Im **Repo-Ordner** (eine Ebene über `website/`):

```bash
python3 -m http.server
```

Dann <http://localhost:8000/website/> öffnen.

## Veröffentlichen (GitHub Pages)

*Settings → Pages → Source: „Deploy from a branch“, Branch `main`, Ordner `/ (root)`.*
Die `index.html` im Repo-Hauptordner leitet automatisch auf `website/` weiter. Die URL von Pages ist das Ziel für den QR-Code.

Danach in `assets/app.js` oben `REPO_URL` eintragen, dann erscheinen die Links „Seite bearbeiten“.
