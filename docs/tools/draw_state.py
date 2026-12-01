# -*- coding: utf-8 -*-
"""Диаграмма состояний учётной записи (sdd/diagrams/state-record.png)."""
import sys
from umldraw import Canvas

c = Canvas(1420, 800)
W = 230
# Состояния
c.state(40, 150, W, 46, "Состоит на учёте")
c.state(520, 150, W, 46, "Направлен на ВВК")
c.state(1000, 150, W, 90, "Проходит ВВК", ["заключения даны", "не всеми специалистами"])
c.state(520, 380, W, 90, "Категория определена", ["entry / вычислить категорию,", "записать дату ВВК"])
c.state(1000, 380, W, 70, "Распределён", ["направление назначено"])
c.state(40, 630, W, 70, "Снят с учёта", ["do / хранение в архиве"])
c.initial(155, 92)
c.final(155, 752)

lbl = lambda x, y, t, a: c.label(x, y, t, anchor=a, bg=False)
# 1 начальный переход
c.path([(155, 102), (155, 150)], end="open")
lbl(163, 126, "add()", "lm")
# 2 Registered -> SentToVvk
c.path([(270, 173), (520, 173)], end="open")
lbl(395, 168, "sendToVvk()", "mb")
# 3 SentToVvk -> Examination
c.path([(750, 173), (1000, 173)], end="open")
lbl(875, 168, "saveVvkResults()\n[не все заключения]", "mb")
# 4 самопереход Examination
c.path([(1080, 150), (1080, 115), (1150, 115), (1150, 150)], end="open")
lbl(1158, 112, "saveVvkResults()\n[не все заключения]", "lm")
# 5 SentToVvk -> Assessed
c.path([(580, 196), (580, 380)], end="open")
lbl(572, 288, "saveVvkResults()\n[все заключения]", "rm")
# 6 Examination -> Assessed
c.path([(1060, 240), (1060, 330), (720, 330), (720, 380)], end="open")
lbl(1068, 285, "saveVvkResults()\n[все заключения]", "lm")
# 7 Assessed -> Assigned
c.path([(750, 415), (1000, 415)], end="open")
lbl(875, 411, "assignService()\n[категория А или Б]", "mb")
# 8 Assessed -> SentToVvk (повторная ВВК)
c.path([(650, 380), (650, 196)], end="open")
lbl(658, 262, "sendToVvk()\n[повторная ВВК,\nкатегория Г]", "lm")
# 9 Assigned -> SentToVvk
c.path([(1230, 415), (1330, 415), (1330, 40), (700, 40), (700, 150)], end="open")
lbl(1000, 46, "sendToVvk() [повторное освидетельствование]", "mt")
# 10 Registered -> Removed
c.path([(100, 196), (100, 630)], end="open")
lbl(108, 420, "removeFromRegister()", "lm")
# 11 Assessed -> Removed
c.path([(600, 470), (600, 650), (270, 650)], end="open")
lbl(435, 646, "removeFromRegister()\n[категория Д, возраст]", "mb")
# 12 Assigned -> Removed
c.path([(1100, 450), (1100, 685), (270, 685)], end="open")
lbl(700, 690, "removeFromRegister() [отправлен в войска]", "mt")
# 13 Removed -> final
c.path([(155, 700), (155, 740)], end="open")
lbl(163, 720, "remove()", "lm")

c.save(sys.argv[1] if len(sys.argv) > 1 else "state-record.png")
