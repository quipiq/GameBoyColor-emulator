#ifndef COLORS_H
#define COLORS_H

// ==========================================
// 1. OUTILS & STYLES DE BASE
// ==========================================
#define RESET           "\033[0m"
#define BOLD            "\033[1m"
#define DIM             "\033[2m"
#define ITALIC          "\033[3m"
#define UNDERLINE       "\033[4m"
#define STRIKETHROUGH   "\033[9m"


#define FG_RGB(r, g, b) "\033[38;2;" #r ";" #g ";" #b "m"
#define BG_RGB(r, g, b) "\033[48;2;" #r ";" #g ";" #b "m"

// ==========================================
// 2. PALETTE DE COULEURS DE TEXTE (RGB)
// ==========================================

// --- Rouges & Roses ---
#define CRIMSON         FG_RGB(220, 20, 60)     // Rouge carmin
#define CORAL           FG_RGB(255, 127, 80)    // Corail
#define SALMON          FG_RGB(250, 128, 114)   // Saumon
#define ROSE            FG_RGB(255, 102, 178)   // Rose vif
#define PINK_PASTEL     FG_RGB(255, 182, 193)   // Rose pastel
#define MAGENTA_VIBRANT FG_RGB(255, 0, 255)     // Magenta pur

// --- Oranges & Jaunes ---
#define ORANGE          FG_RGB(255, 140, 0)     // Orange vif
#define TANGERINE       FG_RGB(255, 165, 0)     // Mandarine
#define AMBER           FG_RGB(255, 191, 0)     // Ambre
#define GOLD            FG_RGB(255, 215, 0)     // Or
#define LEMON           FG_RGB(255, 250, 105)   // Jaune citron pastel
#define PEACH           FG_RGB(255, 218, 185)   // Pêche

// --- Verts ---
#define LIME            FG_RGB(50, 205, 50)     // Vert citron
#define EMERALD         FG_RGB(46, 204, 113)    // Émeraude
#define MINT            FG_RGB(62, 180, 137)    // Vert menthe
#define OLIVE           FG_RGB(128, 128, 0)     // Olive
#define FOREST          FG_RGB(34, 139, 34)     // Vert forêt
#define TEAL            FG_RGB(0, 128, 128)     // Bleu sarcelle

// --- Bleus & Cyans ---
#define SKY_BLUE        FG_RGB(135, 206, 235)   // Bleu ciel
#define CYAN_BRIGHT     FG_RGB(0, 255, 255)     // Cyan électrique
#define TURQUOISE       FG_RGB(64, 224, 208)    // Turquoise
#define DODGER_BLUE     FG_RGB(30, 144, 255)    // Bleu franc
#define ROYAL_BLUE      FG_RGB(65, 105, 225)    // Bleu roi
#define NAVY            FG_RGB(25, 25, 112)     // Bleu marine

// --- Violets ---
#define LAVENDER        FG_RGB(230, 230, 250)   // Lavande clair
#define VIOLET          FG_RGB(138, 43, 226)    // Violet bleu
#define PURPLE          FG_RGB(147, 112, 219)   // Violet moyen
#define PLUM            FG_RGB(221, 160, 221)   // Prune pastel
#define INDIGO          FG_RGB(75, 0, 130)      // Indigo profond

// --- Neutres, Marrons & Gris ---
#define WHITE           FG_RGB(255, 255, 255)   // Blanc pur
#define SILVER          FG_RGB(192, 192, 192)   // Argent / Gris clair
#define GRAY            FG_RGB(128, 128, 128)   // Gris moyen
#define CHARCOAL        FG_RGB(70, 70, 70)      // Gris anthracite
#define BROWN           FG_RGB(165, 42, 42)     // Marron
#define CHOCOLATE       FG_RGB(210, 105, 30)    // Chocolat / Caramel

// ==========================================
// 3. COULEURS DE FOND PRÊTES À L'EMPLOI (BG)
// ==========================================
#define BG_CRIMSON      BG_RGB(220, 20, 60)
#define BG_ORANGE       BG_RGB(255, 140, 0)
#define BG_GOLD         BG_RGB(255, 215, 0)
#define BG_EMERALD      BG_RGB(46, 204, 113)
#define BG_DODGER_BLUE  BG_RGB(30, 144, 255)
#define BG_VIOLET       BG_RGB(138, 43, 226)
#define BG_DARK         BG_RGB(30, 30, 36)      // Fond sombre type éditeur
#define BG_GRAY         BG_RGB(80, 80, 80)

#endif
