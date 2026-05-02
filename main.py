import tkinter as tk
from tkinter import messagebox
import sys
import os

# Add the project directory to path
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))

from menu_window import MenuWindow
from chess_game import ChessGame

def main():
    root = tk.Tk()
    app = MenuWindow(root)
    root.mainloop()

if __name__ == "__main__":
    main()