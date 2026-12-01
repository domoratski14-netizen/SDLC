# -*- coding: utf-8 -*-
"""Диаграмма развёртывания (sdd/diagrams/deployment.png)."""
import sys
from umldraw import Canvas

c = Canvas(1020, 880)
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

# Сервер файлов и сервер Git — под рабочей станцией
c.node(30, 650, 450, 210, ["Файловый сервер отделения", "«device»"])
c.artifact(90, 750, 320, 80, ["«artifact»", "personnel_ГГГГММДД.csv"])
c.path([(255, 590), (255, 664)])
lbl(263, 620, "ЛВС, SMB", "lm")

c.node(540, 650, 450, 210, ["Сервер Git (GitHub)", "«device»"])
c.artifact(600, 750, 320, 80, ["«artifact»", "репозиторий SDLC"])
c.path([(765, 590), (765, 664)])
lbl(773, 620, "HTTPS, SSH", "lm")

c.save(sys.argv[1] if len(sys.argv) > 1 else "deployment.png")
