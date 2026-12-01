# -*- coding: utf-8 -*-
"""Диаграмма последовательности: ВВК и распределение (sdd/diagrams/sequence-vvk.png).

Подписи сообщений размещаются в промежутке между соседними линиями жизни,
поэтому линии не пересекают текст.
"""
import sys
from umldraw import Canvas

X = {"A": 50, "MW": 280, "VD": 490, "MB": 700, "REP": 910, "CSV": 1110, "SD": 1300, "SA": 1490}
NAMES = {"MW": ":MainWindow", "VD": ":VvkDialog", "MB": ":MedicalBoard", "REP": ":PersonnelRepository",
         "CSV": ":CsvStorage", "SD": ":ServiceDialog", "SA": ":ServiceAssignment"}
STEP = 40
FS = 13

c = Canvas(1600, 1700, size=14)
order = list(X)
created = {"VD": None, "SD": None}   # y создания
HEAD_H = 34

# ---- сценарий: (тип, от, к, текст) ----
script = [
    ("msg", "A", "MW", "1: нажатие «Провести ВВК»"),
    ("msg", "MW", "REP", "2: findById(id)"),
    ("ret", "REP", "MW", "3: Conscript"),
    ("create", "MW", "VD", "4: VvkDialog(copy)"),
    ("msg", "MW", "VD", "5: show(hwnd)"),
    ("loop_start", None, None, "loop [для каждого специалиста]"),
    ("msg", "A", "VD", "6: выбор категории"),
    ("msg", "VD", "MB", "7: finalCategory()"),
    ("ret", "MB", "VD", "8: FitnessCategory"),
    ("loop_end", None, None, None),
    ("msg", "A", "VD", "9: «Сохранить»"),
    ("ret", "VD", "MW", "10: true, results()"),
    ("msg", "MW", "REP", "11: saveVvkResults()"),
    ("msg", "REP", "MB", "12: isComplete()"),
    ("ret", "MB", "REP", "13: true"),
    ("self", "REP", None, "14: status = Assessed"),
    ("msg", "REP", "MW", "15: onRepositoryChanged()"),
    ("msg", "MW", "CSV", "16: save(all())"),
    ("ret", "CSV", "MW", "17: true"),
    ("self", "MW", None, "18: refreshList()"),
    ("ret", "REP", "MW", "19: true"),
    ("ret", "MW", "A", "20: «ВВК завершена»"),
    ("sep", None, None, "Распределение по направлению службы"),
    ("msg", "A", "MW", "21: нажатие «Распределить»"),
    ("create", "MW", "SD", "22: ServiceDialog(c)"),
    ("msg", "MW", "SD", "23: show(hwnd)"),
    ("msg", "SD", "SA", "24: recommend(c)"),
    ("ret", "SA", "SD", "25: vector<ServiceOption>"),
    ("msg", "A", "SD", "26: выбор, «Назначить»"),
    ("ret", "SD", "MW", "27: true, selected()"),
    ("msg", "MW", "REP", "28: assignService()"),
    ("msg", "REP", "SA", "29: canAssign(c)"),
    ("ret", "SA", "REP", "30: true"),
    ("msg", "REP", "MW", "31: onRepositoryChanged()"),
    ("ret", "REP", "MW", "32: true"),
    ("ret", "MW", "A", "33: «Распределён»"),
]

# ---- расчёт вертикальных позиций ----
y = 160
ys = []
for kind, a, b, t in script:
    if kind in ("loop_start",):
        y += 14
    ys.append(y)
    if kind == "create":
        created[b] = y
    y += STEP + (18 if kind == "self" else 0) + (14 if kind in ("sep", "loop_end") else 0)
END = y + 10

# активации: (участник, y1, y2)
acts = [("MW", ys[0], ys[21]), ("REP", ys[1], ys[2]), ("VD", ys[4], ys[11]), ("MB", ys[7], ys[8]),
        ("REP", ys[12], ys[20]), ("MB", ys[13], ys[14]), ("CSV", ys[17], ys[18]),
        ("MW", ys[23], ys[35]), ("SD", ys[25], ys[29]), ("SA", ys[26], ys[27]),
        ("REP", ys[30], ys[34]), ("SA", ys[31], ys[32])]

def active(p, yy):
    return any(q == p and y1 <= yy <= y2 for q, y1, y2 in acts)

def edge(p, yy, toward):
    """Координата x конца сообщения у линии жизни p (с учётом активации)."""
    off = 6 if active(p, yy) or p in ("A",) and False else 0
    return X[p] + (off if toward > X[p] else -off)

# ---- заголовки и линии жизни ----
c.actor(X["A"], 14, "Член ВВК")
for p in order[1:]:
    w = c.tw(NAMES[p], "r")[0] + 20
    top = 40 if created.get(p) is None else created[p] - HEAD_H / 2
    c.rect(X[p] - w / 2, top, w, HEAD_H)
    c.text(X[p], top + 9, NAMES[p], "r", anchor="ma")
    c.d.line([c.P(X[p] - w / 2 + 8, top + HEAD_H - 7), c.P(X[p] + w / 2 - 8, top + HEAD_H - 7)], fill="white")
    c.path([(X[p], top + HEAD_H), (X[p], END)], dash=True, width=1)
c.path([(X["A"], 124), (X["A"], END)], dash=True, width=1)
for p, y1, y2 in acts:
    c.rect(X[p] - 6, y1 - 4, 12, y2 - y1 + 8, width=1.2)

def place_label(xa, xb, yy, text):
    """Подпись над стрелкой в первом промежутке между линиями жизни, где она помещается."""
    lo, hi = min(xa, xb), max(xa, xb)
    lines = [X[p] for p in order if lo <= X[p] <= hi]
    w = c.tw(text, "r", FS)[0]
    gaps = list(zip(lines, lines[1:]))
    if xa > xb:
        gaps = gaps[::-1]
    for g1, g2 in gaps:
        if g2 - g1 - 20 >= w:
            x0 = g1 + 10 if xa < xb else g2 - 10 - w
            c.text(x0, yy - FS - 5, text, "r", FS)
            return
    raise SystemExit("подпись не помещается: " + text)

loop_top = None
for (kind, a, b, t), yy in zip(script, ys):
    if kind in ("msg", "ret", "create"):
        xa = edge(a, yy, X[b])
        if kind == "create":
            wbox = c.tw(NAMES[b], "r")[0] + 20
            xb = X[b] - wbox / 2
        else:
            xb = edge(b, yy, X[a])
        c.path([(xa, yy), (xb, yy)], dash=(kind == "ret"), end="open")
        place_label(X[a], X[b], yy, t)
    elif kind == "self":
        x0 = X[a] + 6
        c.path([(x0, yy), (x0 + 34, yy), (x0 + 34, yy + 18), (x0 + 6, yy + 18)], end="open")
        c.text(x0 + 42, yy - 2, t, "r", FS)
    elif kind == "loop_start":
        loop_top = yy - 30
    elif kind == "loop_end":
        x1, x2 = 20, X["MB"] + 80
        c.rect(x1, loop_top, x2 - x1, yy - loop_top - 18, fill=None, width=1.3)
        tw = c.tw(t or "loop", "b", FS)[0]
        lab = "loop [для каждого специалиста]"
        tw = c.tw(lab, "r", FS)[0] + 16
        c.d.polygon([c.P(x1, loop_top), c.P(x1 + tw, loop_top), c.P(x1 + tw, loop_top + 14),
                     c.P(x1 + tw - 8, loop_top + 22), c.P(x1, loop_top + 22)], outline="black",
                    fill="white", width=int(1.3 * c.s))
        c.text(x1 + 6, loop_top + 4, lab, "r", FS)
    elif kind == "sep":
        c.path([(10, yy - 2), (1580, yy - 2)], width=1.2)
        c.path([(10, yy + 2), (1580, yy + 2)], width=1.2)
        g1, g2 = X["MB"], X["REP"]
        tw = c.tw(t, "b", FS)[0] + 16
        bx = (g1 + g2) / 2 - tw / 2
        c.rect(bx, yy - 12, tw, 24, width=1.3)
        c.text(bx + 8, yy - 8, t, "b", FS)

c.save(sys.argv[1] if len(sys.argv) > 1 else "sequence-vvk.png")
print("END", END)
