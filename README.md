# Chess Master - Professional Chess Game

A complete, professional chess game with both **web-based** and **desktop (Python/tkinter)** versions. Play against an AI robot or challenge a friend in local multiplayer.

---

## 📁 Project Structure

```
chess game/
├── index.html          # Web: Landing page / Menu
├── game.html           # Web: Chess game board
├── styles.css          # Web: Styling and animations
├── chess.js            # Web: Chess engine & AI
├── main.py             # Python: Entry point
├── menu_window.py      # Python: Menu UI (tkinter)
├── chess_game.py       # Python: Chess game UI (tkinter)
└── README.md           # This file
```

---

## 🎮 Features

### Core Chess Features
- **Full chess rules**: All piece movements (pawn, knight, bishop, rook, queen, king)
- **Move validation**: Only legal moves allowed
- **Check detection**: King glows red when in check
- **Checkmate detection**: Game ends when king is trapped
- **Stalemate detection**: Game ends when no legal moves available
- **Pawn promotion**: Choose queen, rook, bishop, or knight when reaching the end
- **Move history**: Track all moves in algebraic notation
- **Captured pieces**: Display captured pieces for each player

### Game Modes
- **🤖 Play vs Robot**: Challenge an AI with smart move selection
- **👥 Play vs Friend**: Local multiplayer on the same device

### Additional Features
- **Timer**: 10-minute countdown per player (time out = loss)
- **Offer Draw**: End game and return to menu
- **Resign**: Forfeit and return to menu
- **New Game**: Reset board and restart
- **Responsive design**: Works on desktop and mobile

---

## 🌐 Web Version (HTML/CSS/JS)

### How to Run
1. Open `index.html` in any modern web browser
2. Or serve via local server: `python -m http.server 8080`
3. Navigate to `http://localhost:8080`

### Files Explained

#### `index.html` - Landing Page
- Beautiful animated landing page
- Chess-themed design with pattern background
- Two mode selection buttons with hover effects
- Features showcase section

#### `game.html` - Game Board
- 8x8 chess board with algebraic coordinates (a-h, 1-8)
- Left/right player panels with:
  - Player avatar (♔ / ♚)
  - Timer display
  - Captured pieces area
- Bottom control panel with:
  - Move history
  - Control buttons (New Game, Undo, Draw, Resign)
- Turn indicator
- Modal popups for:
  - Game Over (checkmate, timeout, stalemate)
  - Pawn Promotion (choose piece)

#### `styles.css` - Styling
- Dark theme with modern color scheme
- CSS Grid for chess board layout
- Smooth animations and transitions
- Responsive design for mobile devices
- Highlight effects:
  - Selected piece: yellow glow
  - Valid moves: green dots
  - Valid captures: green square
  - King in check: red pulse

#### `chess.js` - Game Engine
The heart of the web version containing:

**Game State Object**:
- Board representation (8x8 array)
- Current turn tracking
- Selected piece and valid moves
- Timers and move history

**Core Functions**:
- `initBoard()`: Creates initial chess position
- `renderBoard()`: Updates the visual board
- `getValidMoves()`: Calculates legal moves for any piece
- `handleSquareClick()`: Processes user clicks
- `executeMove()`: Moves pieces, handles captures, checks for promotion

**AI (Robot Mode)**:
- `robotMove()`: AI decision making
- Scores moves based on:
  - Capture value (prioritize taking high-value pieces)
  - Center control (prefer squares d4, d5, e4, e5)
  - Pawn advancement
- Picks from top 3 moves with randomness for variety

**Special Rules**:
- `isInCheck()`: Detects if king is under attack
- `isCheckmate()`: Detects game-ending position
- `isStalemate()`: Detects draw by immobilization
- Pawn promotion modal with piece selection

---

## 🐍 Python Version (tkinter)

### How to Run
```bash
pip install Pillow
python main.py
```

### Files Explained

#### `main.py` - Entry Point
- Initializes tkinter root window
- Launches `MenuWindow`
- Handles imports and path setup

#### `menu_window.py` - Menu UI
- 800x600 window with centered layout
- Title: "♚ CHESS GAME ♔"
- Two large buttons:
  - Red button: Play vs Robot
  - Blue button: Play vs Friend
- Button hover effects (color change)
- Launches `ChessGame` when mode selected

#### `chess_game.py` - Game UI & Logic
- 1000x700 game window
- Canvas-based chess board drawing
- Left/right info panels with:
  - Player names and symbols
  - Timer labels (Courier font)
  - Capture displays
- Control buttons on right panel:
  - New Game (green)
  - Menu (orange)
  - Draw (purple)
  - Resign (red)

**Chess Logic**:
- Same move validation as web version
- `get_valid_moves()`: Calculates legal moves
- `is_checkmate()`: Detects checkmate
- `robot_move()`: AI with capture preference
- Timer updates every second

---

## ♟️ Chess Rules Implemented

### Piece Movements
| Piece | Movement | Special |
|-------|----------|---------|
| **Pawn** | 1 forward, 2 from start | Captures diagonally, promotes at end |
| **Knight** | L-shape (2+1) | Jumps over pieces |
| **Bishop** | Diagonals any distance | Stays on color |
| **Rook** | Horizontal/vertical any distance | - |
| **Queen** | Bishop + Rook combined | Most powerful |
| **King** | 1 square any direction | Cannot move into check |

### Game Rules
1. **Turn-based**: White moves first, then alternate
2. **Check**: King under attack must be saved
3. **Checkmate**: King in check with no escape = game over
4. **Stalemate**: No legal moves but not in check = draw
5. **Promotion**: Pawn reaching opposite end becomes Queen/Rook/Bishop/Knight
6. **Time control**: 10 minutes per player, timeout = loss

---

## 🤖 Robot AI Strategy

The AI uses a simple but effective strategy:

1. **Collect all possible moves** for black pieces
2. **Score each move**:
   - Capture bonus: 10x piece value
   - Center control: +1 point for center squares
   - Pawn advancement: +0.3 per rank advanced
   - Random factor: 0-2 points (for variety)
3. **Select from top 3 moves** randomly

This creates an opponent that:
- Takes free pieces when available
- Fights for center control
- Advances pawns
- Has unpredictable elements

---

## 🎨 Design Features

### Color Scheme
- **Background**: Dark navy (`#0f0f1a`, `#1a1a2e`)
- **Board Light**: Wheat (`#f0d9b5`)
- **Board Dark**: Brown (`#b58863`)
- **Highlights**:
  - Selected: Yellow (`#f7dc6f`)
  - Valid move: Green dot (`#7fc97f`)
  - Check: Red pulse (`#ff6b6b`)

### Typography
- Headings: Georgia, Segoe UI
- Timers: Courier New (monospace)
- Body: Arial, sans-serif

### Animations
- Floating chess kings (landing page)
- Button hover effects
- Modal pop-in animation
- Check pulse effect
- Timer low-time warning (red pulse)

---

## 📱 Responsive Design

The web version adapts to screen sizes:
- **Desktop**: Full 60px squares, side-by-side layout
- **Tablet**: 50px squares, stacked panels
- **Mobile**: 40px squares, compact controls

---

## 🔧 Technical Details

### Web Technologies
- **HTML5**: Semantic structure
- **CSS3**: Grid, Flexbox, animations, variables
- **Vanilla JavaScript**: No libraries, pure ES6+
- **No external dependencies**

### Python Technologies
- **tkinter**: GUI framework (built-in)
- **Pillow (PIL)**: Image handling (optional in menu)
- **Standard library only**

---

## 🚀 Future Enhancements

Possible additions:
- Save/load games
- Move undo/redo
- Sound effects
- Online multiplayer
- Difficulty levels for AI
- Opening book for AI
- Chess clock presets (5 min, 15 min, etc.)

---

## 📄 License

Open source project for educational purposes.

---

## 🙏 Credits

- Chess piece symbols: Unicode chess characters
- Design inspiration: Modern dark UI trends
- AI algorithm: Simple minimax-style evaluation

---

**Enjoy playing Chess Master!** ♔♚
