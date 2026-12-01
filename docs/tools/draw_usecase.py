# -*- coding: utf-8 -*-
"""Диаграмма вариантов использования (sdd/diagrams/use-case.png)."""
import sys
from umldraw import Canvas

c = Canvas(1490, 840)
# Граница системы
c.rect(175, 20, 1145, 800, width=1.6)
c.text(747, 32, "Военкомат: учёт личного состава и ВВК", "b", anchor="ma")

A, B, C = 380, 760, 1120          # центры колонок прецедентов
W, H = 250, 62
ucA = {"UC-01": (100, "UC-01 Зарегистрировать\nвоеннообязанного"),
       "UC-02": (195, "UC-02 Изменить\nучётную карточку"),
       "UC-03": (290, "UC-03 Удалить\nошибочную карточку"),
       "UC-05": (385, "UC-05 Направить\nна ВВК"),
       "UC-08": (480, "UC-08 Распределить по\nнаправлению службы"),
       "UC-09": (575, "UC-09 Снять\nс учёта")}
for _, (y, t) in ucA.items():
    c.usecase(A, y, W, H, t)
c.usecase(A, 760, W, H, "UC-04 Найти и\nотфильтровать записи")
c.usecase(B, 147, W, H, "Проверить\nвведённые данные")
c.usecase(B, 560, W, H, "Сохранить\nкартотеку в файл")
c.usecase(C, 360, W, H, "UC-07 Определить\nитоговую категорию")
c.usecase(C, 560, W, H, "UC-06 Внести заключения\nспециалистов ВВК")
c.usecase(C, 680, W, H, "UC-10 Просмотреть\nстатистику")

# Сотрудник учёта — слева, линии через общую шину
bus = 215
c.actor(70, 395, "Сотрудник\nучёта")
c.path([(92, 435), (bus, 435)])
c.path([(bus, 100), (bus, 760)])
for y in [100, 195, 290, 385, 480, 575, 760]:
    c.path([(bus, y), (A - W / 2, y)], end="open")

# Член ВВК — справа
c.actor(1420, 520, "Член ВВК\n(врач)")
c.path([(1398, 560), (C + W / 2, 560)], end="open")
# Начальник отделения — справа, шина
c.actor(1420, 680, "Начальник\nотделения")
c.path([(1398, 720), (1290, 720)])
c.path([(1290, 680), (1290, 800)])
c.path([(1290, 680), (C + W / 2, 680)], end="open")
c.path([(1290, 800), (600, 800), (600, 760), (A + W / 2, 760)], end="open")

# include / extend
c.path([(A + W / 2, 100), (B, 100), (B, 147 - H / 2)], dash=True, end="open")
c.label(590, 100, "«include»", anchor="mb", bg=False)
c.path([(A + W / 2, 195), (B, 195), (B, 147 + H / 2)], dash=True, end="open")
c.label(590, 195, "«include»", anchor="mt", bg=False)
c.path([(A + W / 2, 480), (B, 480), (B, 560 - H / 2)], dash=True, end="open")
c.label(590, 480, "«include»", anchor="mb", bg=False)
c.path([(C - W / 2, 560), (B + W / 2, 560)], dash=True, end="open")
c.label(940, 560, "«include»", anchor="mb", bg=False)
c.path([(C, 360 + H / 2), (C, 560 - H / 2)], dash=True, end="open")
c.label(C + 8, 460, "«extend»", anchor="lm", bg=False)

c.save(sys.argv[1] if len(sys.argv) > 1 else "use-case.png")
