# -*- coding: utf-8 -*-
"""Диаграмма состояний учётной записи (sdd/diagrams/state-record.png)."""
import sys
from umldraw import Canvas

c = Canvas(1490, 750, size=18)
c.frame(10, 10, 1470, 730, "state machine", "Учётная карточка")
c.ox, c.oy = 100, 75
W = 230
lbl = lambda x, y, t, a: c.label(x, y, t, anchor=a, bg=False)

# Составное состояние
c.rect(15, -10, 1340, 500, radius=16)
c.text(685, -2, "На учёте", "b", anchor="ma")
c.hline(15, 1355, 22)
c.state(50, 150, W - 10, 46, "Состоит на учёте")
c.state(520, 150, W, 46, "Направлен на ВВК")
c.state(1000, 150, W, 90, "Проходит ВВК", ["заключения даны", "не всеми специалистами"])
c.state(505, 380, W + 30, 90, "Категория определена", ["entry / вычислить категорию,", "записать дату ВВК"])
c.state(1000, 380, W, 70, "Распределён", ["направление назначено"])
c.state(400, 580, W, 70, "Снят с учёта", ["do / хранение в архиве"])
c.initial(-65, 173)
c.final(900, 615)

c.path([(-55, 173), (50, 173)], end="open")
lbl(-20, 168, "add()", "mb")
c.path([(270, 173), (520, 173)], end="open")
lbl(395, 168, "sendToVvk()", "mb")
c.path([(750, 173), (1000, 173)], end="open")
lbl(875, 168, "saveVvkResults()" + chr(10) + "[не все заключения]", "mb")
c.path([(1080, 150), (1080, 115), (1150, 115), (1150, 150)], end="open")
lbl(1158, 112, "saveVvkResults()" + chr(10) + "[не все заключения]", "lm")
c.path([(580, 196), (580, 380)], end="open")
lbl(572, 288, "saveVvkResults()" + chr(10) + "[все заключения]", "rm")
c.path([(1060, 240), (1060, 330), (720, 330), (720, 380)], end="open")
lbl(1068, 285, "saveVvkResults()" + chr(10) + "[все заключения]", "lm")
c.path([(765, 415), (1000, 415)], end="open")
lbl(882, 411, "assignService()" + chr(10) + "[категория А или Б]", "mb")
c.path([(650, 380), (650, 196)], end="open")
lbl(658, 262, "sendToVvk()" + chr(10) + "[повторная ВВК]", "lm")
c.path([(1230, 415), (1330, 415), (1330, 45), (700, 45), (700, 150)], end="open")
lbl(1000, 50, "sendToVvk() [повторная ВВК]", "mt")
# переходы из составного состояния — возможны из любого вложенного
c.path([(515, 490), (515, 580)], end="open")
lbl(507, 535, "removeFromRegister()", "rm")
c.path([(630, 615), (888, 615)], end="open")
lbl(759, 611, "remove()", "mb")
c.path([(1100, 490), (1100, 615), (912, 615)], end="open")
lbl(1108, 552, "remove() [ошибочная карточка]", "lm")

c.save(sys.argv[1] if len(sys.argv) > 1 else "state-record.png")
