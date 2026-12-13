"""MRS-4 Rev. B - PC score display. Python 3 + Tkinter + pyserial.
Read-only serial protocol: GAME STARTED, OIKEIN, VAARIN, MAX SCORE.
"""
import json
from pathlib import Path
from datetime import datetime
import tkinter as tk
from tkinter import ttk
from dataclasses import dataclass
try:
    import serial
    from serial.tools import list_ports
except ImportError:
    serial = None
    list_ports = None


@dataclass
class Game:
    score: int = 0
    best: int = 0
    phase: str = 'WAITING FOR START'
    active: bool = False

    def feed(self, line):
        line = line.strip()
        if line == 'MRS-4 SYSTEM READY':
            self.score = 0
            self.active = False
            self.phase = 'SYSTEM READY'
        elif line == 'GAME STARTED':
            self.score = 0
            self.active = True
            self.phase = 'GAME RUNNING'
        elif line == 'OIKEIN' and self.active:
            self.score += 1
            self.best = max(self.best, self.score)
        elif line == 'VAARIN' and self.active:
            self.active = False
            self.phase = 'GAME OVER'
        elif line == 'MAX SCORE' and self.active:
            self.active = False
            self.phase = 'MAX SCORE'


class Scoreboard:
    def __init__(self, path):
        self.path = Path(path)
        self.rows = []
        self.error = ''
        try:
            data = json.loads(self.path.read_text(encoding='utf-8'))
            if not isinstance(data, list):
                raise ValueError('Virheellinen tuloslista')
            self.rows = [r for r in data if isinstance(r, dict)
                         and isinstance(r.get('name'), str)
                         and type(r.get('score')) is int and r['score'] > 0
                         and isinstance(r.get('date'), str)]
            self.rows.sort(key=lambda r: -r['score'])
        except FileNotFoundError:
            pass
        except (OSError, ValueError) as err:
            self.error = f'Tuloslistan luku epäonnistui: {err}'

    def add(self, name, score):
        if score <= 0:
            return
        self.rows.append({'name': name.strip()[:30] or 'Pelaaja',
                          'score': score,
                          'date': datetime.now().isoformat(timespec='seconds')})
        self.rows.sort(key=lambda r: -r['score'])
        if self.error:
            raise OSError(self.error)
        temp = self.path.with_suffix('.tmp')
        temp.write_text(json.dumps(self.rows, ensure_ascii=False, indent=2), encoding='utf-8')
        temp.replace(self.path)


class Display:
    BG = '#0b1017'
    FG = '#e2e8f0'
    MUTED = '#93a4b8'
    RED = '#ff4646'
    GREEN = '#58df9b'

    def __init__(self, root):
        self.root = root
        root.title('MRS-4 Rev. B | Alvajarvi Engineering | V1.1 Scoreboard')
        root.geometry('1200x720')
        root.minsize(850, 560)
        root.configure(bg=self.BG)
        self.game = Game()
        self.board = Scoreboard(Path(__file__).resolve().with_name('MRS4_Scoreboard.json'))
        self.player = tk.StringVar(value='Pelaaja')
        self.round_player = 'Pelaaja'
        self.board_status = tk.StringVar(value=self.board.error or 'Tulokset tallentuvat pelin päättyessä.')
        self.ser = None
        self.buffer = b''
        self.demo = False
        self.demo_job = None
        self.fullscreen = False
        self.port = tk.StringVar(value='COM5')
        self.status = tk.StringVar(value='OFFLINE')
        self.score = tk.StringVar(value='0000')
        self.best = tk.StringVar(value='0000')
        self.phase = tk.StringVar(value=self.game.phase)
        self.speed = tk.StringVar(value='--')
        top = tk.Frame(root, bg=self.BG)
        top.pack(fill='x', padx=24, pady=(18, 8))
        tk.Label(top, text='ALVAJÄRVI ENGINEERING  /  2026', bg=self.BG, fg=self.MUTED, font=('Segoe UI', 13, 'bold')).pack(side='left')
        tk.Label(top, textvariable=self.status, bg=self.BG, fg=self.GREEN, font=('Segoe UI', 12, 'bold')).pack(side='right')
        controls = tk.Frame(root, bg=self.BG)
        controls.pack(fill='x', padx=24, pady=5)
        self.ports = ttk.Combobox(controls, textvariable=self.port, width=12)
        self.ports.pack(side='left', padx=(0, 5))
        ttk.Button(controls, text='Päivitä portit', command=self.refresh).pack(side='left', padx=3)
        self.connect_button = ttk.Button(controls, text='Yhdistä', command=self.toggle_connection)
        self.connect_button.pack(side='left', padx=3)
        self.demo_button = ttk.Button(controls, text='Simulaatio', command=self.toggle_demo)
        self.demo_button.pack(side='left', padx=3)
        ttk.Button(controls, text='Koko näyttö (F11)', command=self.toggle_fullscreen).pack(side='right')
        body = tk.Frame(root, bg=self.BG)
        body.pack(fill='both', expand=True, padx=24)
        side = tk.Frame(body, bg='#141d28', width=290)
        side.pack(side='right', fill='y', padx=(14, 0), pady=8)
        side.pack_propagate(False)
        tk.Label(side, text='SCOREBOARD / TOP 10', bg='#141d28', fg=self.FG,
                 font=('Segoe UI', 15, 'bold')).pack(pady=(13, 8))
        tk.Label(side, text='Pelaajan nimi ennen START-painallusta', bg='#141d28', fg=self.MUTED,
                 font=('Segoe UI', 10)).pack()
        ttk.Entry(side, textvariable=self.player).pack(fill='x', padx=14, pady=(4, 10))
        self.board_rows = tk.Frame(side, bg='#141d28')
        self.board_rows.pack(fill='both', expand=True, padx=14)
        self.board_rows.columnconfigure(1, weight=1)
        tk.Label(side, textvariable=self.board_status, bg='#141d28', fg=self.MUTED,
                 wraplength=258, justify='left', font=('Segoe UI', 9)).pack(fill='x', padx=14, pady=10)
        self.refresh_board()
        main = tk.Frame(body, bg=self.BG)
        main.pack(side='left', fill='both', expand=True)
        tk.Label(main, text='MRS-4 REV. B', bg=self.BG, fg=self.FG, font=('Segoe UI', 25, 'bold')).pack(pady=(15, 0))
        tk.Label(main, text='CURRENT SCORE', bg=self.BG, fg=self.MUTED, font=('Segoe UI', 13)).pack()
        self.canvas = tk.Canvas(main, bg=self.BG, highlightthickness=0, height=160)
        self.canvas.pack(fill='both', expand=True, pady=5)
        self.canvas.bind('<Configure>', lambda e: self.draw_score())
        tk.Label(main, textvariable=self.phase, bg=self.BG, fg=self.GREEN, font=('Segoe UI', 19, 'bold')).pack(pady=5)
        footer = tk.Frame(root, bg=self.BG)
        footer.pack(fill='x', padx=24, pady=(6, 12))
        for i, (name, value) in enumerate([('HIGH SCORE / SESSION', self.best), ('SPEED LEVEL', self.speed)]):
            footer.columnconfigure(i, weight=1)
            col = tk.Frame(footer, bg='#141d28')
            col.grid(row=0, column=i, sticky='ew', padx=4)
            tk.Label(col, text=name, bg='#141d28', fg=self.MUTED, font=('Segoe UI', 11)).pack(pady=(8, 0))
            tk.Label(col, textvariable=value, bg='#141d28', fg=self.FG, font=('Consolas', 27, 'bold')).pack(pady=(0, 8))
        self.log = tk.Label(root, text='USB SERIAL • 9600 BAUD • F11 / ESC', bg=self.BG, fg=self.MUTED, font=('Consolas', 10), anchor='w')
        self.log.pack(fill='x', padx=28, pady=(0, 10))
        root.bind('<F11>', lambda e: self.toggle_fullscreen())
        root.bind('<Escape>', lambda e: self.exit_fullscreen())
        root.protocol('WM_DELETE_WINDOW', self.close)
        self.refresh()
        self.update_screen()
        root.after(30, self.poll)

    def refresh_board(self):
        for child in self.board_rows.winfo_children():
            child.destroy()
        for i in range(10):
            row = self.board.rows[i] if i < len(self.board.rows) else None
            bg = '#202d3b' if i % 2 == 0 else '#141d28'
            for col, value in enumerate((f'{i+1:02d}', row['name'][:22] if row else '—',
                                         f"{row['score']:04d}" if row else '----')):
                tk.Label(self.board_rows, text=value, bg=bg,
                         fg=self.GREEN if i == 0 and row else self.FG if row else self.MUTED,
                         font=('Consolas' if col != 1 else 'Segoe UI', 11, 'bold' if col == 2 else 'normal'),
                         anchor='w' if col == 1 else 'center').grid(row=i, column=col, sticky='nsew', padx=0, ipady=3)

    def feed_live(self, line):
        if line == 'GAME STARTED':
            self.round_player = self.player.get().strip()[:30] or 'Pelaaja'
            self.board_status.set(f'Pelaa: {self.round_player}')
        was_active = self.game.active
        self.game.feed(line)
        if was_active and line in ('VAARIN', 'MAX SCORE') and not self.game.active:
            if self.game.score > 0:
                try:
                    self.board.add(self.round_player, self.game.score)
                    self.board_status.set(f'Tallennettu: {self.round_player} / {self.game.score}')
                except OSError as err:
                    self.board_status.set(f'Tallennus epäonnistui: {err}')
                self.refresh_board()
            else:
                self.board_status.set('Nollatulosta ei tallennettu.')

    def draw_score(self):
        c = self.canvas
        c.delete('all')
        w, h = c.winfo_width(), c.winfo_height()
        if w < 10 or h < 10:
            return
        # Seven-segment geometry in a 60 x 100 coordinate system.
        segs = [((8,2),(52,2),(58,8),(52,14),(8,14),(2,8)),
                ((54,16),(60,10),(60,44),(54,50),(48,44),(48,22)),
                ((54,52),(60,58),(60,90),(54,96),(48,90),(48,58)),
                ((8,86),(52,86),(58,94),(52,100),(8,100),(2,94)),
                ((6,52),(12,58),(12,90),(6,96),(0,90),(0,58)),
                ((6,10),(12,16),(12,44),(6,50),(0,44),(0,16)),
                ((8,45),(52,45),(58,51),(52,57),(8,57),(2,51))]
        lit = ['012345','12','01643','01236','1256','05623','056234','012','0123456','012356']
        scale = min((w-24)/282, (h-12)/100)
        x0, y0 = (w-282*scale)/2, (h-100*scale)/2
        for i, digit in enumerate(self.score.get()):
            for j, points in enumerate(segs):
                xy = [v for x,y in points for v in (x0+(i*74+x)*scale, y0+y*scale)]
                c.create_polygon(xy, fill=self.RED if str(j) in lit[int(digit)] else '#2c1a22', outline='')

    def update_screen(self):
        self.score.set(f'{self.game.score:04d}')
        self.best.set(f'{self.game.best:04d}')
        self.phase.set(self.game.phase)
        self.speed.set(f'{1+self.game.score//10:02d}' if self.game.phase in ('GAME RUNNING','GAME OVER','MAX SCORE') else '--')
        self.draw_score()

    def refresh(self):
        if list_ports is not None:
            ports = [p.device for p in list_ports.comports()]
            self.ports['values'] = ports
            if ports and self.port.get() not in ports and not self.ser:
                self.port.set(ports[0])

    def toggle_connection(self):
        if self.ser is not None:
            self.disconnect()
            return
        if serial is None:
            self.status.set('OFFLINE')
            self.log.config(text='Asenna ensin: py -m pip install pyserial')
            return
        if self.demo:
            self.toggle_demo()
        try:
            self.ser = serial.Serial(self.port.get().strip(), 9600, timeout=0)
        except (serial.SerialException, OSError, ValueError) as err:
            self.log.config(text=f'Yhteysvirhe: {err}')
            return
        self.buffer = b''
        self.game = Game(best=self.game.best)
        self.status.set(f'ONLINE • {self.ser.port}')
        self.connect_button.config(text='Katkaise')
        self.log.config(text='Odota käynnistymistä ja paina laitteen START-painiketta.')
        self.update_screen()

    def disconnect(self):
        if self.ser is not None:
            try:
                self.ser.close()
            except OSError:
                pass
        self.ser = None
        self.buffer = b''
        self.game.active = False
        self.game.phase = 'DISCONNECTED'
        self.status.set('OFFLINE')
        self.connect_button.config(text='Yhdistä')
        self.update_screen()

    def poll(self):
        if self.ser is not None:
            try:
                chunk = self.ser.read(min(4096, self.ser.in_waiting))
                if chunk:
                    self.buffer += chunk
                    while b'\n' in self.buffer:
                        raw, self.buffer = self.buffer.split(b'\n', 1)
                        line = raw.decode('utf-8', errors='replace').strip()
                        self.feed_live(line)
                        self.log.config(text=f'RX  >  {line[:160]}')
                    if len(self.buffer) > 4096:
                        self.buffer = b''
                    self.update_screen()
            except (serial.SerialException, OSError) as err:
                self.disconnect()
                self.log.config(text=f'Yhteys katkesi: {err}')
        self.root.after(30, self.poll)

    def toggle_demo(self):
        if self.demo:
            self.demo = False
            if self.demo_job is not None:
                self.root.after_cancel(self.demo_job)
                self.demo_job = None
            self.demo_button.config(text='Simulaatio')
            self.status.set('OFFLINE')
            self.game = Game(best=self.live_best)
            self.update_screen()
            self.log.config(text='Simulaatio päättynyt.')
            self.board_status.set('Tulokset tallentuvat pelin päättyessä.')
            return
        if self.ser is not None:
            self.disconnect()
        self.live_best = self.game.best
        self.demo = True
        self.demo_button.config(text='Lopeta simulaatio')
        self.status.set('SIMULATION • EI LIVE-DATAA')
        self.game = Game()
        self.game.feed('GAME STARTED')
        self.update_screen()
        self.log.config(text='Simuloitu pelitulos. Arduinoa ei tarvita.')
        self.board_status.set('Simulaatiota ei tallenneta tuloslistaan.')
        self.demo_job = self.root.after(350, self.demo_tick)

    def demo_tick(self):
        self.demo_job = None
        if not self.demo:
            return
        if self.game.score < 45:
            self.game.feed('OIKEIN')
            self.update_screen()
            self.demo_job = self.root.after(350, self.demo_tick)
        else:
            self.game.feed('VAARIN')
            self.update_screen()

    def toggle_fullscreen(self):
        self.fullscreen = not self.fullscreen
        self.root.attributes('-fullscreen', self.fullscreen)

    def exit_fullscreen(self):
        self.fullscreen = False
        self.root.attributes('-fullscreen', False)

    def close(self):
        self.disconnect()
        self.root.destroy()


if __name__ == '__main__':
    root = tk.Tk()
    Display(root)
    root.mainloop()
