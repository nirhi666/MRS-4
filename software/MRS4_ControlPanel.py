
import tkinter as tk
import serial

# SARJALIIKENNE

ser = serial.Serial("COM5", 9600, timeout=0)

# KAYTTOLIITTYMA

root = tk.Tk()
root.title("MRS-4 - HMI Control Panel")
root.geometry("760x420")
root.configure(bg="#BFC5C7")
root.resizable(False, False)

colors = ["#EF3939", "#F4D52B", "#32CD59", "#318CFF"]
buttons = []

# OTSIKKO

header = tk.Frame(root, bg="#00858D")
header.pack(fill="x")

tk.Label(
    header,
    text="MRS-4  |  MODULARES REAKTIONSSYSTEM",
    font=("Arial", 16, "bold"),
    bg="#00858D",
    fg="white",
    pady=12
).pack()

# PISTENAYTTO

display = tk.Canvas(
    root,
    width=300,
    height=120,
    bg="#151716",
    highlightthickness=3,
    highlightbackground="#858E8E"
)
display.pack(pady=12)

# 7-SEGMENTTIEN MUODOT

segments = [
    [10, 0, 48, 0, 55, 7, 48, 14, 10, 14, 3, 7],
    [51, 17, 58, 10, 65, 17, 65, 39, 58, 46, 51, 39],
    [51, 57, 58, 50, 65, 57, 65, 79, 58, 86, 51, 79],
    [10, 82, 48, 82, 55, 89, 48, 96, 10, 96, 3, 89],
    [0, 57, 7, 50, 14, 57, 14, 79, 7, 86, 0, 79],
    [0, 17, 7, 10, 14, 17, 14, 39, 7, 46, 0, 39],
    [10, 41, 48, 41, 55, 48, 48, 55, 10, 55, 3, 48]
]

# NUMEROIDEN SEGMENTIT

patterns = [
    "1111110",
    "0110000",
    "1101101",
    "1111001",
    "0110011",
    "1011011",
    "1011111",
    "1110000",
    "1111111",
    "1111011"
]

def show_score(score):
    display.delete("all")

    digits = str(score).zfill(4)[-4:]

    for i, digit in enumerate(digits):

        pattern = patterns[int(digit)]

        for j, segment in enumerate(segments):

            points = []

            for k, value in enumerate(segment):
                if k % 2 == 0:
                    points.append(value + 10 + i * 72)
                else:
                    points.append(value + 12)

            color = "#FF3028" if pattern[j] == "1" else "#301C1B"

            display.create_polygon(
                points,
                fill=color,
                outline=""
            )

show_score(0)

# JARJESTELMAN TILA

status = tk.Label(
    root,
    text="JÄRJESTELMÄ TOIMINTAVALMIS",
    font=("Arial", 13, "bold"),
    bg="#30393C",
    fg="#A8E9A3",
    pady=8
)
status.pack(fill="x", padx=15)

# NELJA PELIRUUTUA

panel = tk.Frame(root, bg="#BFC5C7")
panel.pack(pady=12)

for i in range(4):

    button = tk.Label(
        panel,
        text=str(i + 1),
        bg="#555D60",
        fg="#D0D5D5",
        font=("Arial", 36, "bold"),
        width=4,
        height=2,
        relief="ridge",
        bd=3
    )

    button.grid(row=0, column=i, padx=6)
    buttons.append(button)

# KAYTTOOHJE

instruction = tk.Label(
    root,
    text="KÄYNNISTÄ PELI [ S ]",
    font=("Arial", 18, "bold"),
    bg="#00858D",
    fg="white",
    pady=10
)
instruction.pack(fill="x", padx=15)

# ALATUNNISTE

tk.Label(
    root,
    text="COM5 / 9600 BAUD  |  HMI V0.2  |  ALVAJÄRVI - FINLAND",
    font=("Arial", 10),
    bg="#BFC5C7",
    fg="#435357"
).pack(side="bottom", pady=8)

# NAPPAIMISTON OHJAUS

def key_pressed(event):

    if event.char in ("s", "S"):
        ser.write(b"S")
        print("TX: START", flush=True)
        return

    if event.char in ("1", "2", "3", "4"):
        ser.write(event.char.encode())
        print("TX:", event.char, flush=True)

root.bind("<KeyPress>", key_pressed)

# VALOJEN OHJAUS

def show_led(number):

    for i in range(4):

        if i == number - 1:
            buttons[i].configure(
                bg=colors[i],
                fg="#101010"
            )
        else:
            buttons[i].configure(
                bg="#555D60",
                fg="#D0D5D5"
            )

# ARDUINON VIESTIEN KASITTELY

receive_buffer = b""

def read_arduino():

    global receive_buffer

    receive_buffer += ser.read(ser.in_waiting)

    while b"\n" in receive_buffer:

        line, receive_buffer = receive_buffer.split(b"\n", 1)
        data = line.decode(errors="ignore").strip()

        if data not in ("0", "1", "2", "3", "4"):
            print(data, flush=True)

        if data in ("0", "1", "2", "3", "4"):

            show_led(int(data))

        elif data.startswith("SCORE:"):

            score = int(data.split(":")[1].strip())
            show_score(score)

        elif data == "GAME START":

            status.configure(
                text="PELI KÄYNNISSÄ",
                fg="#A8E9A3"
            )

            instruction.configure(
                text="PELAA [ 1 - 4 ]"
            )

        elif data == "GAME OVER":

            show_led(0)

            status.configure(
                text="PELI PÄÄTTYNYT",
                fg="#FF7979"
            )

            instruction.configure(
                text="KÄYNNISTÄ UUDELLEEN [ S ]"
            )

    root.after(20, read_arduino)

# OHJELMAN SULKEMINEN

def close_program():
    ser.close()
    root.destroy()

root.protocol("WM_DELETE_WINDOW", close_program)

read_arduino()

root.mainloop()
