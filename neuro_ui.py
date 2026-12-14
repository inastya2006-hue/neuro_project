
import matplotlib
matplotlib.use("TkAgg")

import tkinter as tk
from tkinter import ttk, messagebox
import matplotlib.pyplot as plt
import neuro_core


class App:
    def __init__(self, root):
        self.root = root
        root.title("NeuroDynamics — этап 7")

        ttk.Label(root, text="Длительность, мс:").pack(pady=(10, 0))
        self.dur = tk.DoubleVar(value=20.0)
        ttk.Entry(root, textvariable=self.dur).pack()

        ttk.Label(root, text="Шаг dt, мс:").pack(pady=(10, 0))
        self.dt = tk.DoubleVar(value=0.1)
        ttk.Entry(root, textvariable=self.dt).pack()

        ttk.Button(root, text="▶ Запустить",
                   command=self.run).pack(pady=15)

        self.status = ttk.Label(root, text="Готово к запуску")
        self.status.pack()

    def run(self):
        try:
            duration = float(self.dur.get())
            dt = float(self.dt.get())
            if duration <= 0 or dt <= 0:
                raise ValueError("duration и dt должны быть > 0")
        except Exception as e:
            messagebox.showerror("Ошибка ввода", str(e))
            return

        cfg = neuro_core.SimConfig()
        cfg.duration = duration
        cfg.dt = dt

        nc = neuro_core.NeuronConfig()
        nc.id = "N1"

        soma = neuro_core.CompartmentConfig()
        soma.type = "Soma"
        soma.id = "soma"
        soma.capacitance = 1.0
        soma.rest = -65.0
        nc.parts = [soma]
        cfg.neurons.append(nc)

        net = neuro_core.buildNetwork(cfg)

        steps = int(duration / dt) + 1
        times, potentials = [], []
        for _ in range(steps):
            net.step(dt)
            times.append(net.time())
            potentials.append(net.getSomaPotential("N1"))

        self.status.config(
            text=f"Готово: шагов={steps}, спайков={net.spikeCount()}"
        )

        plt.figure(figsize=(7, 4))
        plt.plot(times, potentials, color="royalblue")
        plt.title("Мембранный потенциал (C++ ядро)")
        plt.xlabel("Время, мс")
        plt.ylabel("Потенциал, мВ")
        plt.grid(True)
        plt.tight_layout()
        plt.show()


if __name__ == "__main__":
    root = tk.Tk()
    App(root)
    root.mainloop()