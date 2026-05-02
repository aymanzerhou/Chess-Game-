import tkinter as tk
from tkinter import messagebox
from PIL import Image, ImageTk
import os

class MenuWindow:
    def __init__(self, root):
        self.root = root
        self.root.title("Chess Game")
        self.root.geometry("800x600")
        self.root.configure(bg="#2C3E50")
        
        # Center the window
        self.center_window(800, 600)
        
        # Game mode variable
        self.game_mode = None
        
        # Create UI
        self.create_widgets()
        
    def center_window(self, width, height):
        screen_width = self.root.winfo_screenwidth()
        screen_height = self.root.winfo_screenheight()
        x = (screen_width - width) // 2
        y = (screen_height - height) // 2
        self.root.geometry(f"{width}x{height}+{x}+{y}")
        
    def create_widgets(self):
        # Title
        title_label = tk.Label(
            self.root,
            text="♚ CHESS GAME ♔",
            font=("Georgia", 48, "bold"),
            bg="#2C3E50",
            fg="#ECF0F1"
        )
        title_label.pack(pady=40)
        
        # Subtitle
        subtitle = tk.Label(
            self.root,
            text="Choose Your Opponent",
            font=("Arial", 18),
            bg="#2C3E50",
            fg="#BDC3C7"
        )
        subtitle.pack(pady=10)
        
        # Frame for buttons
        button_frame = tk.Frame(self.root, bg="#2C3E50")
        button_frame.pack(pady=30)
        
        # Robot button
        self.robot_btn = tk.Button(
            button_frame,
            text="🤖 Play vs Robot",
            font=("Arial", 20, "bold"),
            bg="#E74C3C",
            fg="white",
            width=20,
            height=2,
            relief="raised",
            bd=3,
            command=self.select_robot
        )
        self.robot_btn.pack(pady=15)
        
        # Friend button
        self.friend_btn = tk.Button(
            button_frame,
            text="👥 Play vs Friend",
            font=("Arial", 20, "bold"),
            bg="#3498DB",
            fg="white",
            width=20,
            height=2,
            relief="raised",
            bd=3,
            command=self.select_friend
        )
        self.friend_btn.pack(pady=15)
        
        # Button hover effects
        self.robot_btn.bind("<Enter>", lambda e: self.on_enter(self.robot_btn, "#C0392B"))
        self.robot_btn.bind("<Leave>", lambda e: self.on_leave(self.robot_btn, "#E74C3C"))
        self.friend_btn.bind("<Enter>", lambda e: self.on_enter(self.friend_btn, "#2980B9"))
        self.friend_btn.bind("<Leave>", lambda e: self.on_leave(self.friend_btn, "#3498DB"))
        
        # Version info
        version_label = tk.Label(
            self.root,
            text="v1.0 - Professional Chess",
            font=("Arial", 12),
            bg="#2C3E50",
            fg="#7F8C8D"
        )
        version_label.pack(side="bottom", pady=20)
        
    def on_enter(self, button, color):
        button.config(bg=color)
        
    def on_leave(self, button, color):
        button.config(bg=color)
        
    def select_robot(self):
        self.game_mode = "robot"
        self.start_game()
        
    def select_friend(self):
        self.game_mode = "friend"
        self.start_game()
        
    def start_game(self):
        from chess_game import ChessGame
        
        # Hide menu window
        self.root.withdraw()
        
        # Create new game window
        game_window = tk.Toplevel()
        game = ChessGame(game_window, self.game_mode)
        
        # Handle window close
        def on_close():
            game_window.destroy()
            self.root.destroy()
            
        game_window.protocol("WM_DELETE_WINDOW", on_close)