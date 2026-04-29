import tkinter as tk
import os

def run_backend():
    os.system("backend.exe")

root = tk.Tk()
root.title("Hospital Management System")
root.geometry("400x300")
root.configure(bg="#1e1e2f")

title = tk.Label(root, text="Hospital Patient System",
                 font=("Arial", 16, "bold"),
                 bg="#1e1e2f", fg="white")
title.pack(pady=20)

btn1 = tk.Button(root, text="Open Patient System",
                 font=("Arial", 12),
                 bg="#4CAF50", fg="white",
                 command=run_backend)
btn1.pack(pady=10)

btn2 = tk.Button(root, text="Exit",
                 font=("Arial", 12),
                 bg="#f44336", fg="white",
                 command=root.quit)
btn2.pack(pady=10)

root.mainloop()