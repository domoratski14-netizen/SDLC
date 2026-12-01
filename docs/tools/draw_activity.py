# -*- coding: utf-8 -*-
"""Диаграмма активности: прохождение ВВК и распределение (sdd/diagrams/activity-vvk.png)."""
import sys
from umldraw import Canvas

c = Canvas(1010, 1350, size=14)
lbl = lambda x, y, t, a="mm": c.label(x, y, t, anchor=a, bg=False, size=13)
C, S, D = 175, 505, 835          # центры дорожек


def act(cx, cy, text, w=250, h=52):
    c.rect(cx - w / 2, cy - h / 2, w, h, radius=14)
    lines = text.split("\n")
    lh = c.size * 1.2
    top = cy - lh * len(lines) / 2
    for i, t in enumerate(lines):
        c.text(cx, top + i * lh, t, anchor="ma")
    return cy - h / 2, cy + h / 2


def dec(cx, cy, r=15):
    pts = [(cx, cy - r), (cx + r, cy), (cx, cy + r), (cx - r, cy)]
    c.d.polygon([c.P(*p) for p in pts], outline="black", fill="white", width=int(1.4 * c.s))


# Дорожки
for x in (10, 340, 670, 1000):
    c.path([(x, 10), (x, 1340)], width=1.4)
c.path([(10, 10), (1000, 10)], width=1.4)
c.path([(10, 50), (1000, 50)], width=1.4)
for x, t in ((C, "Сотрудник учёта"), (S, "Система"), (D, "Член ВВК (врач)")):
    c.text(x, 20, t, "b", anchor="ma")

# Узлы
c.initial(C, 80)
act(C, 140, "Выбрать военнообязанного\nв списке")
dec(C, 220)
c.text(C + 22, 205, "статус допускает", "r", 13)
c.text(C + 22, 222, "направление?", "r", 13)
act(C, 300, "Нажать «Направить\nна ВВК»")
act(S, 300, "Установить статус\n«Направлен на ВВК»")
c.final(32, 372)
dec(D, 400)
act(D, 470, "Открыть форму\n«Прохождение ВВК»", w=220)
act(D, 560, "Выбрать категорию\nв заключениях врачей", w=220)
act(D, 650, "Нажать «Сохранить»", w=220, h=44)
act(S, 650, "Пересчитать категорию,\nсохранить заключения")
dec(S, 740)
c.text(S - 22, 717, "получены все", "r", 13, anchor="ra")
c.text(S - 22, 734, "7 заключений?", "r", 13, anchor="ra")
act(S, 830, "Установить категорию,\nстатус и дату ВВК")
dec(S, 920)
c.text(S - 22, 897, "категория", "r", 13, anchor="ra")
c.text(S - 22, 914, "А или Б?", "r", 13, anchor="ra")
act(S, 1010, "Сформировать перечень\nнаправлений службы")
act(C, 1010, "Выбрать направление\n(спецназ, ВДВ, ...)")
act(S, 1100, "Назначить направление,\nстатус «Распределён»")
act(D, 1010, "Ознакомиться с решением:\nзапас, отсрочка,\nосвобождение", w=220, h=70)
dec(S, 1180)
act(S, 1255, "Обновить список,\nсохранить картотеку")
c.final(S, 1320)

# Переходы
c.path([(C, 90), (C, 114)], end="open")
c.path([(C, 166), (C, 205)], end="open")
c.path([(C, 235), (C, 274)], end="open")
lbl(C + 8, 254, "[да]", "lm")
c.path([(C - 15, 220), (32, 220), (32, 360)], end="open")
lbl(105, 216, "[нет]", "mb")
c.path([(C + 125, 300), (S - 125, 300)], end="open")
c.path([(S, 326), (S, 360), (D, 360), (D, 385)], end="open")
c.path([(D, 415), (D, 444)], end="open")
c.path([(D, 496), (D, 534)], end="open")
c.path([(D, 586), (D, 628)], end="open")
c.path([(D - 110, 650), (S + 125, 650)], end="open")
c.path([(S, 676), (S, 725)], end="open")
c.path([(S + 15, 740), (975, 740), (975, 400), (D + 15, 400)], end="open")
lbl(688, 736, "[нет] — статус «Проходит ВВК»", "lb")
c.path([(S, 755), (S, 804)], end="open")
lbl(S + 8, 780, "[да]", "lm")
c.path([(S, 856), (S, 905)], end="open")
c.path([(S, 935), (S, 984)], end="open")
lbl(S + 8, 960, "[да]", "lm")
c.path([(S + 15, 920), (D, 920), (D, 975)], end="open")
lbl(700, 916, "[нет]", "mb")
c.path([(S - 125, 1010), (C + 125, 1010)], end="open")
c.path([(C, 1036), (C, 1100), (S - 125, 1100)], end="open")
c.path([(S, 1126), (S, 1165)], end="open")
c.path([(D, 1045), (D, 1180), (S + 15, 1180)], end="open")
c.path([(S, 1195), (S, 1229)], end="open")
c.path([(S, 1281), (S, 1308)], end="open")

c.save(sys.argv[1] if len(sys.argv) > 1 else "activity-vvk.png")
