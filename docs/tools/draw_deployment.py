# -*- coding: utf-8 -*-
"""Диаграмма развёртывания (sdd/diagrams/deployment.png)."""
import sys
from umldraw import Canvas

c = Canvas(1420, 620)
lbl = lambda x, y, t, a="mm": c.label(x, y, t, anchor=a, bg=False, size=13)

# Рабочая станция
c.node(30, 30, 960, 560, ["Рабочая станция сотрудника военкомата", "«device» ПЭВМ x86-64, 4 ГБ ОЗУ"])
c.node(60, 120, 560, 440, ["Windows 10/11 x64", "«execution environment»"])
c.artifact(90, 230, 250, 70, ["«artifact»", "Voenkomat.exe"])
c.artifact(90, 430, 250, 70, ["«artifact»", "personnel.csv"])
c.component(380, 225, 210, 80, "Win32 API\nuser32, gdi32,\ncomctl32 v6")
c.path([(215, 300), (215, 430)], dash=True, end="open")
lbl(223, 365, "«read/write»", "lm")
c.path([(340, 265), (380, 265)], dash=True, end="open")

c.node(720, 150, 230, 80, ["Монитор", "«device» не менее 1280x720"])
c.node(720, 330, 230, 80, ["Клавиатура, мышь", "«device»"])
c.path([(620, 197), (720, 197)])
lbl(670, 193, "HDMI", "mb")
c.path([(620, 377), (720, 377)])
lbl(670, 373, "USB", "mb")

# Сервер файлов
c.node(1080, 60, 300, 220, ["Файловый сервер отделения", "«device»"])
c.artifact(1105, 160, 250, 80, ["«artifact»", "personnel_ГГГГММДД.csv"])
c.path([(1004, 190), (1080, 190)])
lbl(1042, 186, "ЛВС, SMB", "mb")

# Сервер Git
c.node(1080, 340, 300, 220, ["Сервер Git (GitHub)", "«device»"])
c.artifact(1105, 440, 250, 80, ["«artifact»", "репозиторий SDLC"])
c.path([(1004, 470), (1080, 470)])
lbl(1042, 466, "HTTPS, SSH", "mb")

c.save(sys.argv[1] if len(sys.argv) > 1 else "deployment.png")
