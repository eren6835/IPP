/* =========================================================
   Roboterhand Lernkit – Logik der Website
   Normalerweise muss man hier NICHTS ändern.
   Inhalte stehen in inhalte/*.md, die Level-Liste in inhalte/levels.json.
   ========================================================= */

// Link zum GitHub-Repo (für "Diese Seite bearbeiten"). Leer lassen = Link ausblenden.
const REPO_URL = "";          // z. B. "https://github.com/NAME/roboterhand-lernkit"
const REPO_BRANCH = "main";
const SPEICHER_KEY = "roboterhand-lernkit-v1";

/* ---------- Fortschritt im Browser speichern (localStorage) ---------- */
function ladeFortschritt() {
  try { return JSON.parse(localStorage.getItem(SPEICHER_KEY)) || {}; }
  catch { return {}; }
}
function speichereFortschritt(f) {
  try { localStorage.setItem(SPEICHER_KEY, JSON.stringify(f)); } catch { /* privat-Modus */ }
}
function levelStatus(id) {
  const f = ladeFortschritt()[id] || {};
  return { aufgaben: f.aufgaben || {}, fertig: !!f.fertig };
}
function setzeLevelStatus(id, status) {
  const f = ladeFortschritt();
  f[id] = status;
  speichereFortschritt(f);
}

/* ---------- Daten laden ---------- */
async function ladeLevels() {
  const r = await fetch("inhalte/levels.json", { cache: "no-cache" });
  if (!r.ok) throw new Error("levels.json nicht gefunden");
  return (await r.json()).levels;
}

function zeigeLadefehler(ziel, fehler) {
  const lokal = location.protocol === "file:";
  ziel.innerHTML = `<div class="fehler"><strong>Inhalt konnte nicht geladen werden.</strong><br>
    ${lokal
      ? "Du hast die Datei direkt geöffnet (file://). Browser erlauben das Nachladen dann nicht. Starte im Repo-Ordner <code>python3 -m http.server</code> und öffne <code>http://localhost:8000/website/</code>."
      : "Bitte lade die Seite neu. Fehler: " + fehler.message}</div>`;
}

function sterne(n) {
  return `<span class="sterne" title="Schwierigkeit ${n} von 3">${"●".repeat(n)}<span class="aus">${"●".repeat(3 - n)}</span></span>`;
}
function esc(s) {
  return String(s).replace(/[&<>"]/g, c => ({ "&": "&amp;", "<": "&lt;", ">": "&gt;", '"': "&quot;" }[c]));
}

/* =========================================================
   Startseite: Lernpfad zeichnen
   ========================================================= */
async function startseite() {
  const pfad = document.getElementById("pfad");
  let levels;
  try { levels = await ladeLevels(); } catch (e) { zeigeLadefehler(pfad, e); return; }

  let erledigt = 0;
  pfad.innerHTML = levels.map(l => {
    const st = levelStatus(l.id);
    if (st.fertig) erledigt++;
    const klassen = ["station", l.vorschlag ? "ist-vorschlag" : "", st.fertig ? "ist-erledigt" : ""].join(" ");
    const nummer = st.fertig ? "✓" : esc(l.label.replace("Level ", "").replace("Bonus", "★"));
    return `<li class="${klassen}">
      <div class="punkt">${nummer}</div>
      <a class="karte" href="level.html?id=${encodeURIComponent(l.id)}">
        <div class="label">${esc(l.label)}</div>
        <h3>${esc(l.titel)}</h3>
        <p>${esc(l.kurz)}</p>
        <div class="meta">
          <span class="chip">⏱ ${esc(l.dauer)}</span>
          <span class="chip">${sterne(l.schwierigkeit)}</span>
          ${l.vorschlag ? '<span class="chip vorschlag">Vorschlag</span>' : ""}
          ${st.fertig ? '<span class="chip erledigt">Geschafft</span>' : ""}
        </div>
      </a>
    </li>`;
  }).join("");

  // Fortschritt + "Weitermachen"-Knopf
  document.getElementById("fortschritt-text").textContent = `${erledigt} von ${levels.length} Leveln geschafft`;
  document.getElementById("fortschritt-balken").style.width = (100 * erledigt / levels.length) + "%";
  const naechstes = levels.find(l => !levelStatus(l.id).fertig);
  const knopf = document.getElementById("start-knopf");
  if (naechstes && erledigt > 0) {
    knopf.textContent = `Weiter mit ${naechstes.label}`;
    knopf.href = `level.html?id=${encodeURIComponent(naechstes.id)}`;
  } else if (naechstes) {
    knopf.href = `level.html?id=${encodeURIComponent(naechstes.id)}`;
  }
}

/* =========================================================
   Level-Seite: Markdown laden und aufbereiten
   ========================================================= */
const BOX_TITEL = { TIP: "Tipp", NOTE: "Gut zu wissen", WARNING: "Achtung", VORSCHLAG: "Vorschlag – noch nicht im Team abgestimmt" };

// > [!TIP] ... wird zu einer farbigen Box (gleiche Schreibweise wie auf GitHub)
function hinweisBoxen(wurzel) {
  wurzel.querySelectorAll("blockquote").forEach(bq => {
    const erstes = bq.querySelector("p");
    if (!erstes) return;
    const m = erstes.innerHTML.match(/^\s*\[!(TIP|NOTE|WARNING|VORSCHLAG|IMPORTANT|CAUTION)\]\s*(<br>)?\s*/i);
    if (!m) return;
    let typ = m[1].toUpperCase();
    if (typ === "IMPORTANT") typ = "NOTE";
    if (typ === "CAUTION") typ = "WARNING";
    erstes.innerHTML = erstes.innerHTML.slice(m[0].length);
    if (!erstes.innerHTML.trim()) erstes.remove();
    const box = document.createElement("div");
    box.className = "box " + typ.toLowerCase();
    box.innerHTML = `<div class="box-titel">${BOX_TITEL[typ]}</div>` + bq.innerHTML;
    bq.replaceWith(box);
  });
}

// - [ ] Aufgaben werden zu anklickbaren Checkboxen, der Stand wird gespeichert
function aufgaben(wurzel, levelId, beiAenderung) {
  const items = [...wurzel.querySelectorAll("li")].filter(li => li.firstElementChild && li.firstElementChild.matches('input[type="checkbox"]'));
  const status = levelStatus(levelId);
  items.forEach((li, i) => {
    const cb = li.firstElementChild;
    cb.remove();
    li.parentElement.classList.add("aufgaben");
    li.classList.add("aufgabe");
    const label = document.createElement("label");
    const span = document.createElement("span");
    span.innerHTML = li.innerHTML.trim();
    const input = document.createElement("input");
    input.type = "checkbox";
    input.checked = !!status.aufgaben[i];
    li.classList.toggle("fertig", input.checked);
    input.addEventListener("change", () => {
      const st = levelStatus(levelId);
      st.aufgaben[i] = input.checked;
      setzeLevelStatus(levelId, st);
      li.classList.toggle("fertig", input.checked);
      beiAenderung();
    });
    label.append(input, span);
    li.innerHTML = "";
    li.append(label);
  });
  return items.length;
}

async function levelseite() {
  const ziel = document.getElementById("inhalt");
  const id = new URLSearchParams(location.search).get("id") || "1";
  let levels, md;
  try {
    levels = await ladeLevels();
    const level = levels.find(l => l.id === id);
    if (!level) throw new Error(`Level "${id}" gibt es nicht`);
    const r = await fetch("inhalte/" + level.datei, { cache: "no-cache" });
    if (!r.ok) throw new Error(level.datei + " nicht gefunden");
    md = await r.text();
  } catch (e) { zeigeLadefehler(ziel, e); return; }

  const index = levels.findIndex(l => l.id === id);
  const level = levels[index];
  document.title = `${level.label}: ${level.titel} – Roboterhand Lernkit`;

  // Kopfbereich
  document.getElementById("level-label").textContent = level.label;
  document.getElementById("level-titel").textContent = level.titel;
  document.getElementById("level-meta").innerHTML = `
    <span class="chip">⏱ ${esc(level.dauer)}</span>
    <span class="chip">${sterne(level.schwierigkeit)}</span>
    ${level.vorschlag ? '<span class="chip vorschlag">Vorschlag</span>' : ""}`;

  // Markdown → HTML
  ziel.innerHTML = marked.parse(md);
  hinweisBoxen(ziel);

  const balken = document.getElementById("level-balken");
  const text = document.getElementById("level-fortschritt");
  const anzahl = aufgaben(ziel, id, aktualisiere);

  // Abschluss + Navigation
  const vor = levels[index - 1], nach = levels[index + 1];
  const abschluss = document.createElement("div");
  abschluss.className = "abschluss";
  ziel.append(abschluss);

  const nav = document.createElement("div");
  nav.className = "level-nav";
  nav.innerHTML =
    (vor ? `<a href="level.html?id=${encodeURIComponent(vor.id)}"><span class="klein">← zurück</span>${esc(vor.label)}: ${esc(vor.titel)}</a>` : `<a href="index.html#lernpfad"><span class="klein">←</span>Zum Lernpfad</a>`) +
    (nach ? `<a class="rechts" href="level.html?id=${encodeURIComponent(nach.id)}"><span class="klein">weiter →</span>${esc(nach.label)}: ${esc(nach.titel)}</a>` : `<a class="rechts" href="index.html#lernpfad"><span class="klein">→</span>Zum Lernpfad</a>`);
  ziel.append(nav);

  if (REPO_URL) {
    const edit = document.getElementById("bearbeiten");
    edit.href = `${REPO_URL}/edit/${REPO_BRANCH}/website/inhalte/${level.datei}`;
    edit.hidden = false;
  }

  function aktualisiere() {
    const st = levelStatus(id);
    const erledigt = Object.values(st.aufgaben).filter(Boolean).length;
    const prozent = anzahl ? Math.round(100 * erledigt / anzahl) : 0;
    balken.style.width = (st.fertig ? 100 : prozent) + "%";
    text.textContent = anzahl ? `${erledigt} von ${anzahl} Schritten erledigt` : "";
    abschluss.className = "abschluss" + (st.fertig ? " fertig" : "");
    abschluss.innerHTML = st.fertig
      ? `<strong>🎉 ${esc(level.label)} geschafft!</strong><br><button class="knopf" style="margin-top:12px;background:var(--text-leise)">Als nicht erledigt markieren</button>`
      : `<strong>Alles geschafft?</strong><br><button class="knopf" style="margin-top:12px">${esc(level.label)} abschließen</button>`;
    abschluss.querySelector("button").onclick = () => {
      const s = levelStatus(id);
      s.fertig = !s.fertig;
      setzeLevelStatus(id, s);
      aktualisiere();
    };
  }
  aktualisiere();

  // Zu einem Anker springen, falls die URL einen hat
  if (location.hash) document.querySelector(location.hash)?.scrollIntoView();
}

/* ---------- Start ---------- */
document.addEventListener("DOMContentLoaded", () => {
  if (document.getElementById("pfad")) startseite();
  if (document.getElementById("inhalt")) levelseite();
  if (REPO_URL) document.querySelectorAll(".repo-link").forEach(a => { a.href = REPO_URL; a.hidden = false; });
});
