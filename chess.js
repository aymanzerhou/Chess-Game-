// ===== CHESS GAME ENGINE =====

// Game State
const gameState = {
    board: [],
    currentTurn: 'white',
    selectedPiece: null,
    validMoves: [],
    gameMode: 'friend',
    gameOver: false,
    whiteTime: 600,
    blackTime: 600,
    timerInterval: null,
    moveHistory: [],
    whiteCaptures: [],
    blackCaptures: [],
    promotionPending: null,
    lastMove: null,
    moveCount: 0
};

// Piece symbols
const PIECES = {
    'K': '♔', 'Q': '♕', 'R': '♖', 'B': '♗', 'N': '♘', 'P': '♙',
    'k': '♚', 'q': '♛', 'r': '♜', 'b': '♝', 'n': '♞', 'p': '♟'
};

// Piece values for AI
const PIECE_VALUES = {
    'P': 1, 'N': 3, 'B': 3, 'R': 5, 'Q': 9, 'K': 100,
    'p': 1, 'n': 3, 'b': 3, 'r': 5, 'q': 9, 'k': 100
};

// Initialize board
function initBoard() {
    return [
        ['r', 'n', 'b', 'q', 'k', 'b', 'n', 'r'],
        ['p', 'p', 'p', 'p', 'p', 'p', 'p', 'p'],
        [' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '],
        [' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '],
        [' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '],
        [' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '],
        ['P', 'P', 'P', 'P', 'P', 'P', 'P', 'P'],
        ['R', 'N', 'B', 'Q', 'K', 'B', 'N', 'R']
    ];
}

// Get game mode from URL
function getGameMode() {
    const params = new URLSearchParams(window.location.search);
    return params.get('mode') || 'friend';
}

// Initialize game
function initGame() {
    gameState.gameMode = getGameMode();
    gameState.board = initBoard();
    gameState.currentTurn = 'white';
    gameState.selectedPiece = null;
    gameState.validMoves = [];
    gameState.gameOver = false;
    gameState.whiteTime = 600;
    gameState.blackTime = 600;
    gameState.moveHistory = [];
    gameState.whiteCaptures = [];
    gameState.blackCaptures = [];
    gameState.promotionPending = null;
    gameState.lastMove = null;
    gameState.moveCount = 0;
    
    // Update UI
    document.getElementById('modeDisplay').textContent = 
        gameState.gameMode === 'robot' ? 'vs Robot' : 'vs Friend';
    document.getElementById('blackType').textContent = 
        gameState.gameMode === 'robot' ? 'Robot' : 'Human';
    
    renderBoard();
    updateTimerDisplay();
    updateCaptures();
    updateMoveHistory();
    updateTurnIndicator();
    
    // Start timer
    startTimer();
}

// Render the chess board
function renderBoard() {
    const board = document.getElementById('chessBoard');
    board.innerHTML = '';
    
    for (let row = 0; row < 8; row++) {
        for (let col = 0; col < 8; col++) {
            const square = document.createElement('div');
            square.className = `square ${(row + col) % 2 === 0 ? 'light' : 'dark'}`;
            square.dataset.row = row;
            square.dataset.col = col;
            
            // Highlight selected
            if (gameState.selectedPiece && 
                gameState.selectedPiece[0] === row && 
                gameState.selectedPiece[1] === col) {
                square.classList.add('selected');
            }
            
            // Highlight valid moves
            if (gameState.validMoves.some(m => m[0] === row && m[1] === col)) {
                const piece = gameState.board[row][col];
                if (piece !== ' ') {
                    square.classList.add('valid-capture');
                } else {
                    square.classList.add('valid-move');
                }
            }
            
            // Highlight last move
            if (gameState.lastMove) {
                if ((gameState.lastMove.from[0] === row && gameState.lastMove.from[1] === col) ||
                    (gameState.lastMove.to[0] === row && gameState.lastMove.to[1] === col)) {
                    square.style.filter = 'brightness(1.2)';
                }
            }
            
            // Highlight king in check
            const piece = gameState.board[row][col];
            if (piece.toLowerCase() === 'k') {
                const color = piece === 'K' ? 'white' : 'black';
                if (isInCheck(color)) {
                    square.classList.add('check');
                }
            }
            
            // Add piece
            if (piece !== ' ') {
                const pieceEl = document.createElement('span');
                pieceEl.className = `piece ${piece === piece.toUpperCase() ? 'white' : 'black'}`;
                pieceEl.textContent = PIECES[piece];
                square.appendChild(pieceEl);
            }
            
            square.addEventListener('click', () => handleSquareClick(row, col));
            board.appendChild(square);
        }
    }
}

// Handle square click
function handleSquareClick(row, col) {
    if (gameState.gameOver || gameState.promotionPending) return;
    
    // Block human moves during robot turn
    if (gameState.gameMode === 'robot' && gameState.currentTurn === 'black') return;
    
    const piece = gameState.board[row][col];
    const isOwnPiece = (piece !== ' ' && 
        ((piece === piece.toUpperCase() && gameState.currentTurn === 'white') ||
         (piece === piece.toLowerCase() && gameState.currentTurn === 'black')));
    
    if (!gameState.selectedPiece) {
        // Select piece
        if (isOwnPiece) {
            gameState.selectedPiece = [row, col];
            gameState.validMoves = getValidMoves(row, col, piece);
            renderBoard();
        }
    } else {
        const [fromRow, fromCol] = gameState.selectedPiece;
        const move = gameState.validMoves.find(m => m[0] === row && m[1] === col);
        
        if (move) {
            // Execute move
            executeMove(fromRow, fromCol, row, col);
        } else if (isOwnPiece) {
            // Change selection
            gameState.selectedPiece = [row, col];
            gameState.validMoves = getValidMoves(row, col, piece);
            renderBoard();
        } else {
            // Deselect
            gameState.selectedPiece = null;
            gameState.validMoves = [];
            renderBoard();
        }
    }
}

// Get valid moves for a piece
function getValidMoves(row, col, piece) {
    const moves = [];
    const pieceType = piece.toLowerCase();
    const isWhite = piece === piece.toUpperCase();
    
    switch (pieceType) {
        case 'p': // Pawn
            const direction = isWhite ? -1 : 1;
            const startRow = isWhite ? 6 : 1;
            
            // Forward move
            const newRow = row + direction;
            if (newRow >= 0 && newRow < 8 && gameState.board[newRow][col] === ' ') {
                moves.push([newRow, col]);
                
                // Double move from start
                if (row === startRow) {
                    const doubleRow = row + 2 * direction;
                    if (gameState.board[doubleRow][col] === ' ') {
                        moves.push([doubleRow, col]);
                    }
                }
            }
            
            // Captures
            for (const dc of [-1, 1]) {
                const captureCol = col + dc;
                const captureRow = row + direction;
                if (captureCol >= 0 && captureCol < 8 && captureRow >= 0 && captureRow < 8) {
                    const target = gameState.board[captureRow][captureCol];
                    if (target !== ' ' && (target === target.toUpperCase()) !== isWhite) {
                        moves.push([captureRow, captureCol]);
                    }
                }
            }
            break;
            
        case 'r': // Rook
            moves.push(...getStraightMoves(row, col, piece));
            break;
            
        case 'n': // Knight
            const knightMoves = [
                [-2, -1], [-2, 1], [-1, -2], [-1, 2],
                [1, -2], [1, 2], [2, -1], [2, 1]
            ];
            for (const [dr, dc] of knightMoves) {
                const newRow = row + dr;
                const newCol = col + dc;
                if (newRow >= 0 && newRow < 8 && newCol >= 0 && newCol < 8) {
                    const target = gameState.board[newRow][newCol];
                    if (target === ' ' || (target === target.toUpperCase()) !== isWhite) {
                        moves.push([newRow, newCol]);
                    }
                }
            }
            break;
            
        case 'b': // Bishop
            moves.push(...getDiagonalMoves(row, col, piece));
            break;
            
        case 'q': // Queen
            moves.push(...getStraightMoves(row, col, piece));
            moves.push(...getDiagonalMoves(row, col, piece));
            break;
            
        case 'k': // King
            for (let dr = -1; dr <= 1; dr++) {
                for (let dc = -1; dc <= 1; dc++) {
                    if (dr === 0 && dc === 0) continue;
                    const newRow = row + dr;
                    const newCol = col + dc;
                    if (newRow >= 0 && newRow < 8 && newCol >= 0 && newCol < 8) {
                        const target = gameState.board[newRow][newCol];
                        if (target === ' ' || (target === target.toUpperCase()) !== isWhite) {
                            moves.push([newRow, newCol]);
                        }
                    }
                }
            }
            break;
    }
    
    // Filter out moves that put/leave king in check
    return moves.filter(move => {
        const testBoard = gameState.board.map(row => [...row]);
        testBoard[move[0]][move[1]] = piece;
        testBoard[row][col] = ' ';
        return !isKingInCheckTest(testBoard, isWhite ? 'white' : 'black');
    });
}

// Get straight line moves
function getStraightMoves(row, col, piece) {
    const moves = [];
    const isWhite = piece === piece.toUpperCase();
    const directions = [[-1, 0], [1, 0], [0, -1], [0, 1]];
    
    for (const [dr, dc] of directions) {
        for (let i = 1; i < 8; i++) {
            const newRow = row + dr * i;
            const newCol = col + dc * i;
            if (newRow < 0 || newRow >= 8 || newCol < 0 || newCol >= 8) break;
            
            const target = gameState.board[newRow][newCol];
            if (target === ' ') {
                moves.push([newRow, newCol]);
            } else {
                if ((target === target.toUpperCase()) !== isWhite) {
                    moves.push([newRow, newCol]);
                }
                break;
            }
        }
    }
    return moves;
}

// Get diagonal moves
function getDiagonalMoves(row, col, piece) {
    const moves = [];
    const isWhite = piece === piece.toUpperCase();
    const directions = [[-1, -1], [-1, 1], [1, -1], [1, 1]];
    
    for (const [dr, dc] of directions) {
        for (let i = 1; i < 8; i++) {
            const newRow = row + dr * i;
            const newCol = col + dc * i;
            if (newRow < 0 || newRow >= 8 || newCol < 0 || newCol >= 8) break;
            
            const target = gameState.board[newRow][newCol];
            if (target === ' ') {
                moves.push([newRow, newCol]);
            } else {
                if ((target === target.toUpperCase()) !== isWhite) {
                    moves.push([newRow, newCol]);
                }
                break;
            }
        }
    }
    return moves;
}

// Execute a move
function executeMove(fromRow, fromCol, toRow, toCol) {
    const piece = gameState.board[fromRow][fromCol];
    const captured = gameState.board[toRow][toCol];
    
    // Track captures
    if (captured !== ' ') {
        if (captured === captured.toUpperCase()) {
            gameState.blackCaptures.push(captured);
        } else {
            gameState.whiteCaptures.push(captured);
        }
        updateCaptures();
    }
    
    // Move piece
    gameState.board[toRow][toCol] = piece;
    gameState.board[fromRow][fromCol] = ' ';
    
    // Check for pawn promotion
    if (piece.toLowerCase() === 'p') {
        if ((piece === 'P' && toRow === 0) || (piece === 'p' && toRow === 7)) {
            gameState.promotionPending = { row: toRow, col: toCol, piece };
            showPromotionModal();
            return;
        }
    }
    
    // Record move
    const moveNotation = getMoveNotation(fromRow, fromCol, toRow, toCol, piece, captured !== ' ');
    gameState.moveHistory.push(moveNotation);
    gameState.lastMove = { from: [fromRow, fromCol], to: [toRow, toCol] };
    gameState.moveCount++;
    
    // Switch turn
    gameState.currentTurn = gameState.currentTurn === 'white' ? 'black' : 'white';
    gameState.selectedPiece = null;
    gameState.validMoves = [];
    
    renderBoard();
    updateMoveHistory();
    updateTurnIndicator();
    
    // Check for checkmate
    if (isCheckmate(gameState.currentTurn)) {
        endGame(gameState.currentTurn === 'white' ? 'Black' : 'White', 'checkmate');
        return;
    }
    
    // Check for stalemate
    if (isStalemate(gameState.currentTurn)) {
        endGame(null, 'stalemate');
        return;
    }
    
    // Robot move
    if (gameState.gameMode === 'robot' && gameState.currentTurn === 'black' && !gameState.gameOver) {
        setTimeout(robotMove, 500);
    }
}

// Get algebraic notation for move
function getMoveNotation(fromRow, fromCol, toRow, toCol, piece, isCapture) {
    const files = 'abcdefgh';
    const ranks = '87654321';
    const pieceSymbol = piece.toLowerCase() === 'p' ? '' : PIECES[piece.toUpperCase()];
    const captureSymbol = isCapture ? 'x' : '';
    return `${pieceSymbol}${captureSymbol}${files[toCol]}${ranks[toRow]}`;
}

// Show promotion modal
function showPromotionModal() {
    const modal = document.getElementById('promotionModal');
    const isWhite = gameState.promotionPending.piece === 'P';
    const piecesDiv = document.getElementById('promotionPieces');
    
    piecesDiv.innerHTML = '';
    const pieces = isWhite ? ['Q', 'R', 'B', 'N'] : ['q', 'r', 'b', 'n'];
    
    for (const piece of pieces) {
        const btn = document.createElement('button');
        btn.className = 'promo-btn';
        btn.textContent = PIECES[piece];
        btn.onclick = () => selectPromotion(piece.toLowerCase());
        piecesDiv.appendChild(btn);
    }
    
    modal.classList.add('active');
}

// Select promotion piece
function selectPromotion(pieceType) {
    const { row, col, piece } = gameState.promotionPending;
    const newPiece = piece === 'P' ? pieceType.toUpperCase() : pieceType.toLowerCase();
    gameState.board[row][col] = newPiece;
    gameState.promotionPending = null;
    
    document.getElementById('promotionModal').classList.remove('active');
    
    // Continue with turn switch
    gameState.currentTurn = 'black';
    gameState.selectedPiece = null;
    gameState.validMoves = [];
    
    renderBoard();
    updateTurnIndicator();
    
    // Check for checkmate
    if (isCheckmate('black')) {
        endGame('White', 'checkmate');
        return;
    }
    
    // Robot move
    if (gameState.gameMode === 'robot' && !gameState.gameOver) {
        setTimeout(robotMove, 500);
    }
}

// Check if king is in check (using test board)
function isKingInCheckTest(board, color) {
    const king = color === 'white' ? 'K' : 'k';
    let kingPos = null;
    
    for (let r = 0; r < 8; r++) {
        for (let c = 0; c < 8; c++) {
            if (board[r][c] === king) {
                kingPos = [r, c];
                break;
            }
        }
        if (kingPos) break;
    }
    
    if (!kingPos) return false;
    
    // Check if any enemy piece can attack the king
    for (let r = 0; r < 8; r++) {
        for (let c = 0; c < 8; c++) {
            const piece = board[r][c];
            if (piece !== ' ' && (piece === piece.toUpperCase()) !== (color === 'white')) {
                if (canAttack(board, r, c, kingPos[0], kingPos[1], piece)) {
                    return true;
                }
            }
        }
    }
    return false;
}

// Check if a piece can attack a square
function canAttack(board, fromRow, fromCol, toRow, toCol, piece) {
    const pieceType = piece.toLowerCase();
    const isWhite = piece === piece.toUpperCase();
    const dr = toRow - fromRow;
    const dc = toCol - fromCol;
    
    switch (pieceType) {
        case 'p':
            const direction = isWhite ? -1 : 1;
            return dr === direction && Math.abs(dc) === 1;
            
        case 'n':
            return (Math.abs(dr) === 2 && Math.abs(dc) === 1) ||
                   (Math.abs(dr) === 1 && Math.abs(dc) === 2);
                   
        case 'k':
            return Math.abs(dr) <= 1 && Math.abs(dc) <= 1;
            
        case 'r':
            if (dr !== 0 && dc !== 0) return false;
            return isPathClear(board, fromRow, fromCol, toRow, toCol);
            
        case 'b':
            if (Math.abs(dr) !== Math.abs(dc)) return false;
            return isPathClear(board, fromRow, fromCol, toRow, toCol);
            
        case 'q':
            if (dr !== 0 && dc !== 0 && Math.abs(dr) !== Math.abs(dc)) return false;
            return isPathClear(board, fromRow, fromCol, toRow, toCol);
    }
    return false;
}

// Check if path is clear
function isPathClear(board, fromRow, fromCol, toRow, toCol) {
    const dr = Math.sign(toRow - fromRow);
    const dc = Math.sign(toCol - fromCol);
    let r = fromRow + dr;
    let c = fromCol + dc;
    
    while (r !== toRow || c !== toCol) {
        if (board[r][c] !== ' ') return false;
        r += dr;
        c += dc;
    }
    return true;
}

// Check if current player is in check
function isInCheck(color) {
    return isKingInCheckTest(gameState.board, color);
}

// Check for checkmate
function isCheckmate(color) {
    if (!isInCheck(color)) return false;
    
    // Check if any piece has valid moves
    for (let r = 0; r < 8; r++) {
        for (let c = 0; c < 8; c++) {
            const piece = gameState.board[r][c];
            if (piece !== ' ' && 
                ((piece === piece.toUpperCase() && color === 'white') ||
                 (piece === piece.toLowerCase() && color === 'black'))) {
                const moves = getValidMoves(r, c, piece);
                if (moves.length > 0) return false;
            }
        }
    }
    return true;
}

// Check for stalemate
function isStalemate(color) {
    if (isInCheck(color)) return false;
    
    // Check if any piece has valid moves
    for (let r = 0; r < 8; r++) {
        for (let c = 0; c < 8; c++) {
            const piece = gameState.board[r][c];
            if (piece !== ' ' && 
                ((piece === piece.toUpperCase() && color === 'white') ||
                 (piece === piece.toLowerCase() && color === 'black'))) {
                const moves = getValidMoves(r, c, piece);
                if (moves.length > 0) return false;
            }
        }
    }
    return true;
}

// Robot AI move
function robotMove() {
    if (gameState.gameOver || gameState.currentTurn !== 'black') return;
    
    const moves = [];
    
    // Collect all possible moves
    for (let r = 0; r < 8; r++) {
        for (let c = 0; c < 8; c++) {
            const piece = gameState.board[r][c];
            if (piece !== ' ' && piece === piece.toLowerCase()) {
                const pieceMoves = getValidMoves(r, c, piece);
                for (const move of pieceMoves) {
                    moves.push({
                        from: [r, c],
                        to: move,
                        piece,
                        captured: gameState.board[move[0]][move[1]]
                    });
                }
            }
        }
    }
    
    if (moves.length === 0) return;
    
    // Score moves
    for (const move of moves) {
        let score = 0;
        
        // Capture value
        if (move.captured !== ' ') {
            score += PIECE_VALUES[move.captured] * 10;
        }
        
        // Piece development (prefer moves that develop pieces)
        const pieceValue = PIECE_VALUES[move.piece.toUpperCase()];
        if (pieceValue < 9) { // Not king or queen
            score += Math.random() * 2;
        }
        
        // Center control
        if (move.to[0] >= 2 && move.to[0] <= 5 && move.to[1] >= 2 && move.to[1] <= 5) {
            score += 1;
        }
        
        // Advance pawns
        if (move.piece === 'p') {
            score += (7 - move.to[0]) * 0.3;
        }
        
        move.score = score;
    }
    
    // Sort by score and pick best
    moves.sort((a, b) => b.score - a.score);
    
    // Add some randomness for variety
    const topMoves = moves.slice(0, Math.min(3, moves.length));
    const selected = topMoves[Math.floor(Math.random() * topMoves.length)];
    
    // Execute the move
    gameState.selectedPiece = selected.from;
    gameState.validMoves = [selected.to];
    executeMove(selected.from[0], selected.from[1], selected.to[0], selected.to[1]);
}

// Timer functions
function startTimer() {
    if (gameState.timerInterval) clearInterval(gameState.timerInterval);
    gameState.timerInterval = setInterval(updateTimer, 1000);
}

function updateTimer() {
    if (gameState.gameOver) return;
    
    if (gameState.currentTurn === 'white') {
        gameState.whiteTime--;
    } else {
        gameState.blackTime--;
    }
    
    updateTimerDisplay();
    
    // Check for timeout
    if (gameState.whiteTime <= 0) {
        endGame('Black', 'timeout');
    } else if (gameState.blackTime <= 0) {
        endGame('White', 'timeout');
    }
}

function updateTimerDisplay() {
    const whiteTimer = document.getElementById('whiteTimer');
    const blackTimer = document.getElementById('blackTimer');
    
    whiteTimer.textContent = formatTime(gameState.whiteTime);
    blackTimer.textContent = formatTime(gameState.blackTime);
    
    // Update active timer styling
    whiteTimer.classList.toggle('active', gameState.currentTurn === 'white');
    blackTimer.classList.toggle('active', gameState.currentTurn === 'black');
    
    // Low time warning
    whiteTimer.classList.toggle('low-time', gameState.whiteTime < 60);
    blackTimer.classList.toggle('low-time', gameState.blackTime < 60);
}

function formatTime(seconds) {
    const mins = Math.floor(seconds / 60);
    const secs = seconds % 60;
    return `${mins}:${secs.toString().padStart(2, '0')}`;
}

// Update UI functions
function updateCaptures() {
    const whiteCaptures = document.getElementById('whiteCaptures');
    const blackCaptures = document.getElementById('blackCaptures');
    
    whiteCaptures.innerHTML = gameState.whiteCaptures
        .map(p => PIECES[p])
        .join('');
    blackCaptures.innerHTML = gameState.blackCaptures
        .map(p => PIECES[p])
        .join('');
}

function updateMoveHistory() {
    const movesList = document.getElementById('movesList');
    
    if (gameState.moveHistory.length === 0) {
        movesList.innerHTML = '<span class="move-entry">No moves yet</span>';
        return;
    }
    
    movesList.innerHTML = gameState.moveHistory
        .map((move, i) => {
            const moveNum = Math.floor(i / 2) + 1;
            const isWhite = i % 2 === 0;
            const prefix = isWhite ? `${moveNum}.` : '';
            return `<span class="move-entry">${prefix}${move}</span>`;
        })
        .join('');
    
    // Scroll to bottom
    movesList.scrollTop = movesList.scrollHeight;
}

function updateTurnIndicator() {
    const indicator = document.getElementById('turnIndicator');
    indicator.textContent = `${gameState.currentTurn === 'white' ? "White" : "Black"}'s Turn`;
}

// End game
function endGame(winner, reason) {
    gameState.gameOver = true;
    clearInterval(gameState.timerInterval);
    
    const modal = document.getElementById('gameOverModal');
    const title = document.getElementById('gameOverTitle');
    const message = document.getElementById('gameOverMessage');
    
    if (reason === 'stalemate') {
        title.textContent = 'Game Over';
        message.textContent = 'Stalemate! Game is a draw.';
    } else if (reason === 'timeout') {
        title.textContent = 'Time\'s Up!';
        message.textContent = `${winner} wins on time!`;
    } else {
        title.textContent = 'Checkmate!';
        message.textContent = `${winner} wins!`;
    }
    
    modal.classList.add('active');
}

function closeModal() {
    document.getElementById('gameOverModal').classList.remove('active');
}

// Control functions
function newGame() {
    clearInterval(gameState.timerInterval);
    initGame();
}

function undoMove() {
    // Simplified undo - reset to initial position
    if (confirm('Undo will reset to the starting position. Continue?')) {
        newGame();
    }
}

function offerDraw() {
    if (confirm('Offer a draw?')) {
        gameState.gameOver = true;
        clearInterval(gameState.timerInterval);
        window.location.href = 'index.html';
    }
}

function resign() {
    if (confirm('Are you sure you want to resign?')) {
        gameState.gameOver = true;
        clearInterval(gameState.timerInterval);
        window.location.href = 'index.html';
    }
}

// Initialize on page load
document.addEventListener('DOMContentLoaded', initGame);
