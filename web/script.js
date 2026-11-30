const DICTIONNAIRE_SECOURS = [
  "MAISON", "TABLE", "LIVRE", "ARBRE", "SOLEIL", "LUNE", "MER", "TERRE",
  "VENT", "FEU", "EAU", "ROUGE", "BLEU", "VERT", "NOIR", "BLANC",
  "CHAT", "CHIEN", "OISEAU", "FLEUR", "JARDIN", "ROUTE", "VILLE",
  "NUIT", "JOUR", "TEMPS", "MONDE", "COEUR", "MAIN", "PIED", "TETE",
  "AMI", "AMIE", "ECOLE", "CLASSE", "CODE", "JEU", "MOT", "MOTS",
  "DUEL", "LETTRE", "SCORE", "POINT", "GAGNER", "JOUER", "PARLER",
  "LIRE", "ECRIRE", "COURIR", "SAUTER", "AIMER", "VIVRE", "RIVE",
  "PORT", "FORT", "SORT", "MORT", "BORD", "NORD", "SUD", "EST",
  "OUEST", "PAIN", "VIN", "SEL", "MIEL", "LAIT", "CAFE", "THE"
];

let DICTIONNAIRE = new Set(DICTIONNAIRE_SECOURS);

const NB_MANCHES = 3;
const DUREE_MANCHE = 60;
const NB_LETTRES = 9;

let etat = {
  manche: 1,
  score: 0,
  tempsRestant: DUREE_MANCHE,
  lettres: [],
  selection: [],
  motsTrouves: [],
  timerId: null
};

const elRound = document.getElementById("round-display");
const elTimer = document.getElementById("timer-display");
const elScore = document.getElementById("score-display");
const elPreview = document.getElementById("word-preview");
const elFeedback = document.getElementById("feedback");
const elGrid = document.getElementById("letters-grid");
const elWordsList = document.getElementById("words-list");
const elWordsCount = document.getElementById("words-count");
const elModal = document.getElementById("end-modal");
const elFinalScore = document.getElementById("final-score");
const elFinalSummary = document.getElementById("final-summary");

async function chargerDictionnaire() {
  try {
    const res = await fetch("../data/dictionnaire.txt");
    if (!res.ok) throw new Error(`HTTP ${res.status}`);
    const texte = await res.text();
    const mots = texte
      .split(/\r?\n/)
      .map(m => m.trim().toUpperCase())
      .filter(m => m.length >= 2);
    if (mots.length > 0) {
      DICTIONNAIRE = new Set(mots);
    }
  } catch (err) {
    console.warn("Dictionnaire externe non chargé, utilisation du secours :", err);
  }
  demarrerPartie();
}

function genererLettres() {
  const voyelles = "AAAEEEIIIOOU";
  const consonnes = "BBCCDDFFGGHHJLLMMNNPPRRSSSTTTV";
  const tirage = [];
  for (let i = 0; i < 4; i++) {
    tirage.push(voyelles[Math.floor(Math.random() * voyelles.length)]);
  }
  for (let i = 4; i < NB_LETTRES; i++) {
    tirage.push(consonnes[Math.floor(Math.random() * consonnes.length)]);
  }
  return melangerTableau(tirage);
}

function melangerTableau(arr) {
  const copie = [...arr];
  for (let i = copie.length - 1; i > 0; i--) {
    const j = Math.floor(Math.random() * (i + 1));
    [copie[i], copie[j]] = [copie[j], copie[i]];
  }
  return copie;
}

function calculerPoints(mot) {
  if (mot.length < 3) return 1;
  if (mot.length <= 4) return mot.length * 2;
  if (mot.length <= 6) return mot.length * 3;
  return mot.length * 5;
}

function afficherFeedback(message, type) {
  elFeedback.textContent = message;
  elFeedback.className = `feedback ${type}`; }  function rendreInterface() { elRound.textContent = `${etat.manche} / ${NB_MANCHES}`; elScore.textContent = etat.score; const mins = String(Math.floor(etat.tempsRestant / 60)).padStart(2, "0"); const secs = String(etat.tempsRestant \% 60).padStart(2, "0"); elTimer.textContent = `${mins}:${secs}`;  const motActuel = etat.selection.map(idx => etat.lettres[idx]).join(""); elPreview.innerHTML = motActuel ? motActuel : '<span class="placeholder">Cliquez sur les lettres ou tapez un mot...</span>';  elGrid.innerHTML = ""; etat.lettres.forEach((lettre, index) => { const btn = document.createElement("button"); btn.className = "letter-tile"; btn.textContent = lettre; btn.disabled = etat.selection.includes(index); btn.addEventListener("click", () => { etat.selection.push(index); afficherFeedback("", ""); rendreInterface(); }); elGrid.appendChild(btn); });  elWordsCount.textContent = etat.motsTrouves.length; elWordsList.innerHTML = ""; if (etat.motsTrouves.length === 0) { elWordsList.innerHTML = '<li class="empty-state">Aucun mot validé pour l\'instant.</li>'; } else { etat.motsTrouves.forEach(item => { const li = document.createElement("li"); li.innerHTML = `<span>${item.mot}</span><span class="word-pts">+${item.points} pts</span>`; elWordsList.appendChild(li); }); } }  function validerMot() { const mot = etat.selection.map(idx => etat.lettres[idx]).join(""); if (mot.length < 2) { afficherFeedback("Mot trop court (minimum 2 lettres).", "error"); return; } if (!DICTIONNAIRE.has(mot)) { afficherFeedback(`"${mot}" est absent du dictionnaire.`, "error");
    etat.selection = [];
    rendreInterface();
    return;
  }
  if (etat.motsTrouves.some(m => m.mot === mot)) {
    afficherFeedback(`"${mot}" a déjà été trouvé.`, "error");
    etat.selection = [];
    rendreInterface();
    return;
  }

  const points = calculerPoints(mot);
  etat.score += points;
  etat.motsTrouves.unshift({ mot, points });
  etat.selection = [];
  afficherFeedback(`Bravo ! "${mot}" validé (+${points} points).`, "success");
  rendreInterface();
}

function mancheSuivante() {
  if (etat.manche < NB_MANCHES) {
    etat.manche++;
    etat.tempsRestant = DUREE_MANCHE;
    etat.lettres = genererLettres();
    etat.selection = [];
    afficherFeedback(`Début de la manche ${etat.manche} !`, "success"); rendreInterface(); } else { terminerPartie(); } }  function terminerPartie() { clearInterval(etat.timerId); elFinalScore.textContent = `${etat.score} pts`;
  elFinalSummary.textContent = `Vous avez trouvé ${etat.motsTrouves.length} mot(s) au cours des${NB_MANCHES} manches.`;
  elModal.classList.remove("hidden");
}

function demarrerPartie() {
  clearInterval(etat.timerId);
  etat = {
    manche: 1,
    score: 0,
    tempsRestant: DUREE_MANCHE,
    lettres: genererLettres(),
    selection: [],
    motsTrouves: [],
    timerId: null
  };
  elModal.classList.add("hidden");
  afficherFeedback("", "");
  rendreInterface();

  etat.timerId = setInterval(() => {
    etat.tempsRestant--;
    if (etat.tempsRestant <= 0) {
      mancheSuivante();
    } else {
      rendreInterface();
    }
  }, 1000);
}

document.getElementById("btn-submit").addEventListener("click", validerMot);
document.getElementById("btn-clear").addEventListener("click", () => {
  etat.selection = [];
  rendreInterface();
});
document.getElementById("btn-shuffle").addEventListener("click", () => {
  etat.lettres = melangerTableau(etat.lettres);
  etat.selection = [];
  rendreInterface();
});
document.getElementById("btn-next").addEventListener("click", mancheSuivante);
document.getElementById("btn-restart").addEventListener("click", demarrerPartie);

document.addEventListener("keydown", e => {
  if (!elModal.classList.contains("hidden")) return;
  if (e.key === "Enter") {
    validerMot();
  } else if (e.key === "Backspace") {
    etat.selection.pop();
    rendreInterface();
  } else if (/^[a-zA-Z]$/.test(e.key)) {
    const lettre = e.key.toUpperCase();
    const index = etat.lettres.findIndex(
      (l, i) => l === lettre && !etat.selection.includes(i)
    );
    if (index !== -1) {
      etat.selection.push(index);
      rendreInterface();
    }
  }
});

chargerDictionnaire();