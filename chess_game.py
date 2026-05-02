import tkinter as tk
from tkinter import messagebox
import math
import random
import time

class ChessGame:
    def __init__(self, root, game_mode):
        self.root = root
        self.game_mode = game_mode
        self.root.title("Chess Game - " + ("vs Robot" if game_mode == "robot" else "vs Friend"))
        self.root.geometry("1000x700")
        self.root.configure(bg="#1a1a2e")
        
        # Game state
        self.board_size = 8
        self.selected_piece = None
        self.current_turn = "white"
        self.game_over = False
        self.white_time = 600  # 10 minutes
        self.black_time = 600
        self.timer_running = False
        
        # Chess board (8x8 grid)
        # Using standard chess notation: uppercase for white, lowercase for black
        self.board = [
            ['r', 'n', 'b', 'q', 'k', 'b', 'n', 'r'],
            ['p', 'p', 'p', 'p', 'p', 'p', 'p', 'p'],
            [' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '],
            [' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '],
            [' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '],
            [' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '],
            ['P', 'P', 'P', 'P', 'P', 'P', 'P', 'P'],
            ['R', 'N', 'B', 'Q', 'K', 'B', 'N', 'R']
        ]
        
        # Piece symbols
        self.pieces = {
            'K': '♔', 'Q': '♕', 'R': '♖', 'B': '♗', 'N': '♘', 'P': '♙',
            'k': '♚', 'q': '♛', 'r': '♜', 'b': '♝', 'n': '♞', 'p': '♟'
        }
        
        # Valid moves
        self.valid_moves = []
        
        # Center window
        self.center_window(1000, 700)
        
        # Create UI
        self.create_widgets()
        
        # Start timer
        self.start_timer()
        
    def center_window(self, width, height):
        screen_width = self.root.winfo_screenwidth()
        screen_height = self.root.winfo_screenheight()
        x = (screen_width - width) // 2
        y = (screen_height - height) // 2
        self.root.geometry(f"{width}x{height}+{x}+{y}")
        
    def create_widgets(self):
        # Main container
        main_frame = tk.Frame(self.root, bg="#1a1a2e")
        main_frame.pack(expand=True, fill="both", padx=20, pady=20)
        
        # Left panel - Player info
        left_panel = tk.Frame(main_frame, bg="#1a1a2e")
        left_panel.pack(side="left", fill="y", padx=10)
        
        # White player info
        self.white_info = self.create_player_info(left_panel, "White", "♔", "#ECF0F1")
        self.white_info.pack(pady=10)
        
        # Black player info
        self.black_info = self.create_player_info(left_panel, "Black", "♚", "#2C3E50")
        self.black_info.pack(pady=10)
        
        # Center - Chess board
        board_frame = tk.Frame(main_frame, bg="#16213e", relief="raised", bd=3)
        board_frame.pack(side="left", expand=True, fill="both")
        
        self.canvas = tk.Canvas(board_frame, bg="#16213e", highlightthickness=0)
        self.canvas.pack(expand=True, fill="both", padx=10, pady=10)
        
        self.canvas.bind("<Button-1>", self.on_click)
        
        # Right panel - Game controls
        right_panel = tk.Frame(main_frame, bg="#1a1a2e")
        right_panel.pack(side="left", fill="y", padx=10)
        
        # Game info
        info_frame = tk.Frame(right_panel, bg="#1a1a2e")
        info_frame.pack(pady=10)
        
        self.turn_label = tk.Label(
            info_frame,
            text="White's Turn",
            font=("Arial", 16, "bold"),
            bg="#1a1a2e",
            fg="#ECF0F1"
        )
        self.turn_label.pack(pady=10)
        
        # New game button
        new_game_btn = tk.Button(
            info_frame,
            text="🔄 New Game",
            font=("Arial", 14),
            bg="#27AE60",
            fg="white",
            width=12,
            height=1,
            command=self.new_game
        )
        new_game_btn.pack(pady=5)
        
        # Menu button
        menu_btn = tk.Button(
            info_frame,
            text="🏠 Menu",
            font=("Arial", 14),
            bg="#E67E22",
            fg="white",
            width=12,
            height=1,
            command=self.go_to_menu
        )
        menu_btn.pack(pady=5)
        
        # Draw button
        draw_btn = tk.Button(
            info_frame,
            text="🤝 Offer Draw",
            font=("Arial", 14),
            bg="#9B59B6",
            fg="white",
            width=12,
            height=1,
            command=self.offer_draw
        )
        draw_btn.pack(pady=5)
        
        # Resign button
        resign_btn = tk.Button(
            info_frame,
            text="🏳️ Resign",
            font=("Arial", 14),
            bg="#E74C3C",
            fg="white",
            width=12,
            height=1,
            command=self.resign
        )
        resign_btn.pack(pady=5)
        
        # Capture info
        capture_frame = tk.Frame(right_panel, bg="#1a1a2e")
        capture_frame.pack(pady=20)
        
        tk.Label(
            capture_frame,
            text="Captured Pieces",
            font=("Arial", 12, "bold"),
            bg="#1a1a2e",
            fg="#ECF0F1"
        ).pack()
        
        self.white_captures = tk.Label(
            capture_frame,
            text="",
            font=("Arial", 10),
            bg="#1a1a2e",
            fg="#BDC3C7",
            wraplength=100
        )
        self.white_captures.pack()
        
        self.black_captures = tk.Label(
            capture_frame,
            text="",
            font=("Arial", 10),
            bg="#1a1a2e",
            fg="#BDC3C7",
            wraplength=100
        )
        self.black_captures.pack()
        
        # Draw board
        self.draw_board()
        
    def create_player_info(self, parent, name, symbol, fg_color):
        frame = tk.Frame(parent, bg="#0f3460", relief="raised", bd=2)
        frame.pack(fill="x", pady=5)
        
        name_label = tk.Label(
            frame,
            text=f"{symbol} {name}",
            font=("Arial", 14, "bold"),
            bg="#0f3460",
            fg=fg_color
        )
        name_label.pack(pady=5)
        
        timer_label = tk.Label(
            frame,
            text="10:00",
            font=("Courier", 24, "bold"),
            bg="#0f3460",
            fg="#F39C12",
            width=8
        )
        timer_label.pack(pady=5)
        
        if name == "White":
            self.white_timer_label = timer_label
        else:
            self.black_timer_label = timer_label
            
        return frame
        
    def draw_board(self):
        self.canvas.delete("all")
        
        # Get canvas dimensions
        width = self.canvas.winfo_width()
        height = self.canvas.winfo_height()
        
        if width <= 1:
            width = 560
            height = 560
            
        # Calculate square size
        self.square_size = min(width, height) // 8
        
        # Center the board
        board_size = self.square_size * 8
        offset_x = (width - board_size) // 2
        offset_y = (height - board_size) // 2
        
        self.board_offset = (offset_x, offset_y)
        
        # Draw squares
        for row in range(8):
            for col in range(8):
                x1 = offset_x + col * self.square_size
                y1 = offset_y + row * self.square_size
                x2 = x1 + self.square_size
                y2 = y1 + self.square_size
                
                # Alternate colors
                if (row + col) % 2 == 0:
                    color = "#F5DEB3"  # Light square
                else:
                    color = "#8B4513"  # Dark square
                    
                # Highlight selected square
                if self.selected_piece and self.selected_piece[0] == row and self.selected_piece[1] == col:
                    color = "#F7DC6F"
                    
                # Highlight valid moves
                if (row, col) in self.valid_moves:
                    color = "#82E0AA"
                    
                self.canvas.create_rectangle(x1, y1, x2, y2, fill=color, outline="#333")
                
        # Draw pieces
        for row in range(8):
            for col in range(8):
                piece = self.board[row][col]
                if piece != ' ':
                    x = offset_x + col * self.square_size + self.square_size // 2
                    y = offset_y + row * self.square_size + self.square_size // 2
                    
                    # Determine piece color
                    if piece.isupper():
                        piece_color = "#FFFFFF"
                    else:
                        piece_color = "#000000"
                    
                    # Draw piece symbol
                    font_size = int(self.square_size * 0.7)
                    self.canvas.create_text(
                        x, y,
                        text=self.pieces[piece],
                        font=("Arial", font_size),
                        fill=piece_color,
                        anchor="center"
                    )
                    
        # Draw column labels
        cols = ['a', 'b', 'c', 'd', 'e', 'f', 'g', 'h']
        for i, col in enumerate(cols):
            x = offset_x + i * self.square_size + self.square_size // 2
            y = offset_y + board_size + 15
            self.canvas.create_text(x, y, text=col, font=("Arial", 12), fill="#ECF0F1")
            
        # Draw row labels
        for i in range(8):
            x = offset_x - 15
            y = offset_y + i * self.square_size + self.square_size // 2
            self.canvas.create_text(x, y, text=str(8-i), font=("Arial", 12), fill="#ECF0F1")
            
    def on_click(self, event):
        if self.game_over:
            return
            
        # Calculate clicked square
        offset_x, offset_y = self.board_offset
        col = (event.x - offset_x) // self.square_size
        row = (event.y - offset_y) // self.square_size
        
        if 0 <= row < 8 and 0 <= col < 8:
            self.handle_square_click(row, col)
            
    def handle_square_click(self, row, col):
        piece = self.board[row][col]
        
        # Check if it's the current player's piece
        is_white_turn = self.current_turn == "white"
        is_own_piece = (piece.isupper() and is_white_turn) or (piece.islower() and not is_white_turn)
        
        if self.selected_piece is None:
            # Selecting a piece
            if piece != ' ' and is_own_piece:
                self.selected_piece = (row, col)
                self.valid_moves = self.get_valid_moves(row, col, piece)
                self.draw_board()
        else:
            # Moving or deselecting
            if (row, col) in self.valid_moves:
                self.move_piece(self.selected_piece[0], self.selected_piece[1], row, col)
                self.selected_piece = None
                self.valid_moves = []
                self.draw_board()
                
                # Check for robot move
                if self.game_mode == "robot" and not self.game_over:
                    self.root.after(500, self.robot_move)
            else:
                # Check if clicking on own piece
                if piece != ' ' and is_own_piece:
                    self.selected_piece = (row, col)
                    self.valid_moves = self.get_valid_moves(row, col, piece)
                    self.draw_board()
                else:
                    self.selected_piece = None
                    self.valid_moves = []
                    self.draw_board()
                    
    def get_valid_moves(self, row, col, piece):
        moves = []
        piece_type = piece.lower()
        
        if piece_type == 'p':  # Pawn
            direction = -1 if piece.isupper() else 1
            start_row = 6 if piece.isupper() else 1
            
            # Forward move
            new_row = row + direction
            if 0 <= new_row < 8 and self.board[new_row][col] == ' ':
                moves.append((new_row, col))
                
                # Double move from start
                if row == start_row:
                    new_row = row + 2 * direction
                    if self.board[new_row][col] == ' ':
                        moves.append((new_row, col))
            
            # Captures
            for dc in [-1, 1]:
                new_col = col + dc
                new_row = row + direction
                if 0 <= new_col < 8 and 0 <= new_row < 8:
                    target = self.board[new_row][new_col]
                    if target != ' ' and ((target.isupper() and piece.islower()) or (target.islower() and piece.isupper())):
                        moves.append((new_row, new_col))
                        
        elif piece_type == 'r':  # Rook
            moves = self.get_straight_moves(row, col, piece)
            
        elif piece_type == 'n':  # Knight
            knight_moves = [
                (-2, -1), (-2, 1), (-1, -2), (-1, 2),
                (1, -2), (1, 2), (2, -1), (2, 1)
            ]
            for dr, dc in knight_moves:
                new_row, new_col = row + dr, col + dc
                if 0 <= new_row < 8 and 0 <= new_col < 8:
                    target = self.board[new_row][new_col]
                    if target == ' ' or ((target.isupper() and piece.islower()) or (target.islower() and piece.isupper())):
                        moves.append((new_row, new_col))
                        
        elif piece_type == 'b':  # Bishop
            moves = self.get_diagonal_moves(row, col, piece)
            
        elif piece_type == 'q':  # Queen
            moves = self.get_straight_moves(row, col, piece) + self.get_diagonal_moves(row, col, piece)
            
        elif piece_type == 'k':  # King
            for dr in [-1, 0, 1]:
                for dc in [-1, 0, 1]:
                    if dr == 0 and dc == 0:
                        continue
                    new_row, new_col = row + dr, col + dc
                    if 0 <= new_row < 8 and 0 <= new_col < 8:
                        target = self.board[new_row][new_col]
                        if target == ' ' or ((target.isupper() and piece.islower()) or (target.islower() and piece.isupper())):
                            moves.append((new_row, new_col))
                            
        return moves
        
    def get_straight_moves(self, row, col, piece):
        moves = []
        directions = [(-1, 0), (1, 0), (0, -1), (0, 1)]
        
        for dr, dc in directions:
            for i in range(1, 8):
                new_row, new_col = row + dr * i, col + dc * i
                if 0 <= new_row < 8 and 0 <= new_col < 8:
                    target = self.board[new_row][new_col]
                    if target == ' ':
                        moves.append((new_row, new_col))
                    else:
                        if (target.isupper() and piece.islower()) or (target.islower() and piece.isupper()):
                            moves.append((new_row, new_col))
                        break
                else:
                    break
                    
        return moves
        
    def get_diagonal_moves(self, row, col, piece):
        moves = []
        directions = [(-1, -1), (-1, 1), (1, -1), (1, 1)]
        
        for dr, dc in directions:
            for i in range(1, 8):
                new_row, new_col = row + dr * i, col + dc * i
                if 0 <= new_row < 8 and 0 <= new_col < 8:
                    target = self.board[new_row][new_col]
                    if target == ' ':
                        moves.append((new_row, new_col))
                    else:
                        if (target.isupper() and piece.islower()) or (target.islower() and piece.isupper()):
                            moves.append((new_row, new_col))
                        break
                else:
                    break
                    
        return moves
        
    def move_piece(self, from_row, from_col, to_row, to_col):
        piece = self.board[from_row][from_col]
        captured = self.board[to_row][to_col]
        
        # Track captures
        if captured != ' ':
            if captured.isupper():
                self.black_captured = getattr(self, 'black_captured', []) + [captured]
            else:
                self.white_captured = getattr(self, 'white_captured', []) + [captured]
            self.update_capture_display()
        
        # Move piece
        self.board[to_row][to_col] = piece
        self.board[from_row][from_col] = ' '
        
        # Pawn promotion
        if piece.lower() == 'p':
            if (piece.isupper() and to_row == 0) or (piece.islower() and to_row == 7):
                self.board[to_row][to_col] = 'Q' if piece.isupper() else 'q'
        
        # Switch turn
        self.current_turn = "black" if self.current_turn == "white" else "white"
        self.turn_label.config(text=f"{self.current_turn.capitalize()}'s Turn")
        
        # Check for checkmate
        if self.is_checkmate():
            self.game_over = True
            winner = "White" if self.current_turn == "black" else "Black"
            messagebox.showinfo("Game Over", f"Checkmate! {winner} wins!")
            
    def update_capture_display(self):
        white_caps = getattr(self, 'white_captured', [])
        black_caps = getattr(self, 'black_captured', [])
        
        self.white_captures.config(text="White: " + " ".join([self.pieces.get(p, p) for p in white_caps]))
        self.black_captures.config(text="Black: " + " ".join([self.pieces.get(p, p) for p in black_caps]))
        
    def is_checkmate(self):
        # Simple checkmate detection - check if king is in check and no valid moves
        king_pos = self.find_king(self.current_turn)
        if king_pos:
            if self.is_in_check(king_pos[0], king_pos[1], self.current_turn):
                # Check if any piece can move
                for row in range(8):
                    for col in range(8):
                        piece = self.board[row][col]
                        if piece != ' ' and ((piece.isupper() and self.current_turn == "white") or (piece.islower() and self.current_turn == "black")):
                            moves = self.get_valid_moves(row, col, piece)
                            if moves:
                                return False
                return True
        return False
        
    def find_king(self, color):
        king = 'K' if color == "white" else 'k'
        for row in range(8):
            for col in range(8):
                if self.board[row][col] == king:
                    return (row, col)
        return None
        
    def is_in_check(self, row, col, color):
        # Check if the king's position is under attack
        enemy_color = "black" if color == "white" else "white"
        enemy_pieces = []
        
        for r in range(8):
            for c in range(8):
                piece = self.board[r][c]
                if piece != ' ' and ((piece.isupper() and enemy_color == "white") or (piece.islower() and enemy_color == "black")):
                    enemy_pieces.append((r, c, piece))
                    
        for r, c, piece in enemy_pieces:
            moves = self.get_valid_moves(r, c, piece)
            if (row, col) in moves:
                return True
        return False
        
    def robot_move(self):
        if self.game_over or self.current_turn != "black":
            return
            
        # Simple robot AI - random move with some basic strategy
        black_pieces = []
        for row in range(8):
            for col in range(8):
                piece = self.board[row][col]
                if piece.islower():
                    black_pieces.append((row, col, piece))
                    
        # Shuffle for randomness
        random.shuffle(black_pieces)
        
        for row, col, piece in black_pieces:
            moves = self.get_valid_moves(row, col, piece)
            if moves:
                # Prefer captures and center control
                scored_moves = []
                for to_row, to_col in moves:
                    score = 0
                    target = self.board[to_row][to_col]
                    if target != ' ':
                        score += self.get_piece_value(target)
                    # Prefer center squares
                    if 2 <= to_row <= 5 and 2 <= to_col <= 5:
                        score += 1
                    scored_moves.append((to_row, to_col, score))
                    
                scored_moves.sort(key=lambda x: x[2], reverse=True)
                best_move = scored_moves[0]
                
                self.move_piece(row, col, best_move[0], best_move[1])
                self.draw_board()
                return
                
    def get_piece_value(self, piece):
        values = {'P': 1, 'N': 3, 'B': 3, 'R': 5, 'Q': 9, 'K': 100}
        return values.get(piece.upper(), 0)
        
    def start_timer(self):
        self.update_timer()
        
    def update_timer(self):
        if not self.game_over:
            if self.current_turn == "white":
                if self.white_time > 0:
                    self.white_time -= 1
            else:
                if self.black_time > 0:
                    self.black_time -= 1
                    
            # Update display
            self.white_timer_label.config(text=self.format_time(self.white_time))
            self.black_timer_label.config(text=self.format_time(self.black_time))
            
            # Check for timeout
            if self.white_time <= 0:
                self.game_over = True
                messagebox.showinfo("Game Over", "Black wins on time!")
            elif self.black_time <= 0:
                self.game_over = True
                messagebox.showinfo("Game Over", "White wins on time!")
            else:
                self.root.after(1000, self.update_timer)
                
    def format_time(self, seconds):
        mins = seconds // 60
        secs = seconds % 60
        return f"{mins:02d}:{secs:02d}"
        
    def new_game(self):
        # Reset the game
        self.board = [
            ['r', 'n', 'b', 'q', 'k', 'b', 'n', 'r'],
            ['p', 'p', 'p', 'p', 'p', 'p', 'p', 'p'],
            [' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '],
            [' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '],
            [' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '],
            [' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '],
            ['P', 'P', 'P', 'P', 'P', 'P', 'P', 'P'],
            ['R', 'N', 'B', 'Q', 'K', 'B', 'N', 'R']
        ]
        self.current_turn = "white"
        self.white_time = 600
        self.black_time = 600
        self.game_over = False
        self.selected_piece = None
        self.valid_moves = []
        self.white_captured = []
        self.black_captured = []
        
        self.turn_label.config(text="White's Turn")
        self.update_capture_display()
        self.draw_board()
        
    def go_to_menu(self):
        self.root.destroy()
        
    def offer_draw(self):
        if messagebox.askyesno("Draw", "Do you want to offer a draw?"):
            self.game_over = True
            self.go_to_menu()
            
    def resign(self):
        if messagebox.askyesno("Resign", "Are you sure you want to resign?"):
            self.game_over = True
            self.go_to_menu()