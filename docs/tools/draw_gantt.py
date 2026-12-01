# -*- coding: utf-8 -*-
"""Диаграммы Ганта планов реализации (docs/plan/plan-v1.png, plan-v2.png, plan-v3.png)."""
import sys
from umldraw import Canvas

WEEKS = ["И1\n30.11–06.12", "И2\n07.12–13.12", "И3\n14.12–20.12", "И4\n21.12–27.12", "И5\n28.12–03.01",
         "И6\n04.01–10.01"]


def gantt(path, rows, weeks, deadline_week, title_note):
    """rows: (подпись, исполнитель, начало_в_неделях, длительность_в_неделях, штриховка)."""
    LW, WW, RH, TOP = 420, 150, 34, 70
    W = LW + WW * len(weeks) + 30
    H = TOP + RH * len(rows) + 70
    c = Canvas(W, H, size=14)
    # сетка недель
    for i, wk in enumerate(weeks):
        x = LW + i * WW
        c.rect(x, 10, WW, TOP - 10)
        l1, l2 = wk.split("\n")
        c.text(x + WW / 2, 16, l1, "b", anchor="ma")
        c.text(x + WW / 2, 36, l2, "r", 12, anchor="ma")
        c.path([(x, TOP), (x, TOP + RH * len(rows))], width=0.8)
    c.path([(LW + WW * len(weeks), TOP), (LW + WW * len(weeks), TOP + RH * len(rows))], width=0.8)
    c.rect(10, 10, LW - 10, TOP - 10)
    c.text(20, 30, "Функция (оценка, ч)", "b")
    for r, (name, who, start, dur, hatch) in enumerate(rows):
        y = TOP + r * RH
        c.path([(10, y + RH), (LW + WW * len(weeks), y + RH)], width=0.6)
        c.text(20, y + 9, name, "r", 13)
        if dur <= 0:
            continue
        x0, x1 = LW + start * WW, LW + (start + dur) * WW
        fill = (210, 210, 210) if who == "M" else (255, 255, 255)
        c.d.rectangle([*c.P(x0 + 2, y + 7), *c.P(x1 - 2, y + RH - 7)], fill=fill, outline="black",
                      width=int(1.2 * c.s))
        if who == "J":
            xx = x0 + 6
            while xx < x1 - 6:
                c.d.line([c.P(xx, y + RH - 8), c.P(min(xx + 10, x1 - 3), y + 8)], fill="black",
                         width=int(0.8 * c.s))
                xx += 10
    c.path([(10, TOP), (10, TOP + RH * len(rows))], width=1)
    # срок выпуска
    xd = LW + deadline_week * WW
    c.path([(xd, TOP - 6), (xd, TOP + RH * len(rows) + 6)], width=2.4)
    c.text(xd - 6, TOP + RH * len(rows) + 10, "Срок выпуска 1.0", "b", 13, anchor="ra")
    # легенда
    ly = TOP + RH * len(rows) + 36
    c.d.rectangle([*c.P(20, ly), *c.P(50, ly + 16)], fill=(210, 210, 210), outline="black")
    c.text(58, ly, "основной разработчик", "r", 13)
    if any(r[1] == "J" for r in rows):
        c.d.rectangle([*c.P(260, ly), *c.P(290, ly + 16)], fill="white", outline="black")
        for xx in range(262, 290, 8):
            c.d.line([c.P(xx, ly + 15), c.P(min(xx + 8, 289), ly + 1)], fill="black")
        c.text(298, ly, "младший разработчик", "r", 13)
    c.text(W - 20, ly, title_note, "r", 13, anchor="ra")
    c.save(path)


# План 1 (раунд 1): 20 ч/неделя, 1 разработчик
v1 = [("F1 Учётная карточка (16)", "M", 0, 0.8, 0), ("F2 Хранение CSV (8)", "M", 0.8, 0.4, 0),
      ("F4 Направление и ВВК (20)", "M", 1.2, 1.0, 0), ("F5 Итоговая категория (6)", "M", 2.2, 0.3, 0),
      ("F3 Поиск и фильтры (10)", "M", 2.5, 0.5, 0), ("F6 Снятие с учёта (4)", "M", 3.0, 0.2, 0),
      ("F8 Интерфейс хаки (10)", "M", 3.2, 0.5, 0), ("F7 Статистика (6)", "M", 3.7, 0.3, 0),
      ("F14 Экспорт в Excel (24)", "M", 4.0, 1.2, 0), ("F11 Тесты, документация (12)", "M", 5.2, 0.6, 0)]
gantt(sys.argv[1] + "/plan-v1.png", v1, WEEKS, 5, "итого 116 ч, 6 итераций")

# План 2 (после раунда 1): экспорт понижен до 50 и вынесен за выпуск
v2 = [("F1 Учётная карточка (16)", "M", 0, 0.8, 0), ("F2 Хранение CSV (8)", "M", 0.8, 0.4, 0),
      ("F4 Направление и ВВК (20)", "M", 1.2, 1.0, 0), ("F5 Итоговая категория (6)", "M", 2.2, 0.3, 0),
      ("F3 Поиск и фильтры (10)", "M", 2.5, 0.5, 0), ("F6 Снятие с учёта (4)", "M", 3.0, 0.2, 0),
      ("F8 Интерфейс хаки (10)", "M", 3.2, 0.5, 0), ("F7 Статистика (6)", "M", 3.7, 0.3, 0),
      ("F11 Тесты, документация (12)", "M", 4.0, 0.6, 0), ("F14 Экспорт в Excel (24) — после 1.0", "M", 0, 0, 0)]
gantt(sys.argv[1] + "/plan-v2.png", v2, WEEKS[:5], 5, "итого 92 ч, 5 итераций")

# План 3 (после раунда 2): + распределение (F9), подсветка (F12); junior с итерации 3
v3 = [("F1 Учётная карточка (16)", "M", 0, 0.8, 0), ("F2 Хранение CSV (8)", "M", 0.8, 0.4, 0),
      ("F4 Направление и ВВК (20)", "M", 1.2, 1.0, 0), ("F13 Ввод младшего разработчика (4)", "M", 2.2, 0.2, 0),
      ("F5 Итоговая категория (6)", "M", 2.4, 0.3, 0),
      ("F9 Распределение по службам (18)", "M", 2.7, 0.9, 0), ("F3 Поиск и фильтры (10)", "M", 3.6, 0.5, 0),
      ("F6 Снятие с учёта (4)", "M", 4.1, 0.2, 0), ("F8 Интерфейс хаки (10)", "J", 2.4, 0.9, 0),
      ("F7 Статистика (3)", "J", 3.3, 0.3, 0), ("F12 Подсветка, проверка ввода (6)", "J", 3.6, 0.5, 0),
      ("F11 Тесты, документация (12)", "J", 4.1, 0.9, 0)]
gantt(sys.argv[1] + "/plan-v3.png", v3, WEEKS[:5], 5, "итого 117 ч: основной 86 ч, младший 31 ч")
