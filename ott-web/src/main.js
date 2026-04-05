// ==========================================
// OTT SYSTEM LOGIC (JS Translation of C++ OOP)
// ==========================================

class Content {
  constructor(title, type, isPremium) {
    this.title = title;
    this.type = type; // "Movie" or "Series"
    this.isPremium = isPremium;
  }
}

class User {
  constructor(username) {
    this.username = username;
  }
  accessContent(content) {
    throw new Error("Must be implemented securely by Free/Premium roles");
  }
}

class FreeUser extends User {
  accessContent(content) {
    if (content.isPremium) {
      showToast(`🔒 Access Denied! '${content.title}' is Premium Content.`, "err");
      return false;
    }
    showToast(`▶️ Native Player: Streaming '${content.title}'`);
    return true;
  }
}

class PremiumUser extends User {
  accessContent(content) {
    showToast(`▶️ Premium Player: Streaming '${content.title}' in 4K HDR!`);
    return true;
  }
}

// Global State
const state = {
  activeUser: null,
  isPremium: false,
  history: []
};

// Catalog Seeding
const catalog = [
  new Content("Inception", "Movie", true),
  new Content("The Open Road", "Documentary", false),
  new Content("Breaking Bad", "Series", true),
  new Content("The Office", "Series", false),
  new Content("Batman: Dark Knight", "Movie", true),
];

// UI Node References
const els = {
  authView: document.getElementById('authView'),
  dashboardView: document.getElementById('dashboardView'),
  loginBtn: document.getElementById('loginBtn'),
  userInp: document.getElementById('usernameInput'),
  welcomeMsg: document.getElementById('welcomeMsg'),
  roleBadge: document.getElementById('roleBadge'),
  logoutBtn: document.getElementById('logoutBtn'),
  catalogGrid: document.getElementById('catalogGrid'),
  toast: document.getElementById('toast'),
  recMsg: document.getElementById('recEngineMsg'),
  platforms: document.querySelectorAll('.platform-btn')
};

// --- View Router ---
function switchView(viewName) {
  document.querySelectorAll('.view').forEach(v => v.classList.remove('active'));
  document.getElementById(viewName).classList.add('active');
}

function showToast(msg, type="info") {
  els.toast.textContent = msg;
  els.toast.classList.add('show');
  setTimeout(() => els.toast.classList.remove('show'), 3000);
}

// --- Logic Binding ---
els.loginBtn.addEventListener('click', () => {
  const name = els.userInp.value.trim();
  if(!name) return showToast("Enter username", "err");
  
  // Default to free
  state.isPremium = false;
  state.activeUser = new FreeUser(name);
  state.history = []; // Reset history per session for demo
  
  updateDashboard();
  switchView('dashboardView');
  showToast("Logged in successfully");
});

els.logoutBtn.addEventListener('click', () => {
  state.activeUser = null;
  els.userInp.value = "";
  switchView('authView');
});

// Subscription Simulator (Polymorphism Upgrade)
els.platforms.forEach(btn => {
  btn.addEventListener('click', (e) => {
    const plat = e.target.dataset.platform;
    // Upgrade user to Premium Polymorphic Type
    state.isPremium = true;
    state.activeUser = new PremiumUser(state.activeUser.username);
    showToast(`Subscribed to ${plat.toUpperCase()}! Poly-user context upgraded to Premium.`);
    updateDashboard(); // re-render view rules
  });
});

// Fake ML Engine
function calculateRecs() {
  if(state.history.length === 0) return "Watch content to train the ML model.";
  if(state.history.some(h => h.includes("Batman") || h.includes("Inception"))) {
    return "🔥 Recommendation Engine: We suggest 'Action & Thrillers'";
  }
  return "🍿 Recommendation Engine: We suggest 'Comedy & Drama'";
}

// Renders
function updateDashboard() {
  els.welcomeMsg.textContent = `Welcome, ${state.activeUser.username}`;
  els.roleBadge.textContent = state.isPremium ? "PREMIUM" : "FREE";
  els.roleBadge.className = `badge ${state.isPremium ? 'premium' : 'free'}`;
  els.recMsg.textContent = calculateRecs();
  
  // Clean Catalog
  els.catalogGrid.innerHTML = "";
  catalog.forEach(item => {
    const el = document.createElement('div');
    el.className = "content-item";
    const badgeHtml = `<span class="badge ${item.isPremium ? 'premium':'free'}">${item.isPremium ? 'Premium':'Free'}</span>`;
    
    el.innerHTML = `
      <span class="type-badge">${item.type}</span>
      <h4>${item.title}</h4>
      ${badgeHtml}
    `;
    
    el.addEventListener('click', () => {
       // Polymorphism in action: activeUser handles security inherently!
       const played = state.activeUser.accessContent(item);
       if (played) {
         state.history.push(item.title);
         updateDashboard(); // Update recommendations based on new history tracking
       }
    });
    
    els.catalogGrid.appendChild(el);
  });
}
