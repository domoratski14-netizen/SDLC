# -*- coding: utf-8 -*-
"""Диаграмма компонентов (sdd/diagrams/component.png).

Подсистемы показаны с внутренней структурой: порты, предоставляемые («леденец»)
и требуемые («гнездо») интерфейсы, соединители делегирования и сборки.
"""
import sys
from umldraw import Canvas

c = Canvas(1420, 790, size=18)


def icon(x, y):
    c.rect(x, y, 16, 20, width=1)
    c.rect(x - 5, y + 4, 10, 4, width=1)
    c.rect(x - 5, y + 12, 10, 4, width=1)


def subsystem(x, y, w, h, name):
    c.rect(x, y, w, h, width=1.5)
    a, b = c.tw("«subsystem» ")[0], c.tw(name, "b")[0]
    x0 = x + (w - a - b) / 2 - 8
    c.text(x0, y + 9, "«subsystem» ")
    c.text(x0 + a, y + 9, name, "b")
    icon(x + w - 26, y + 7)
    c.hline(x, x + w, y + 34)
    c.text(x + w / 2, y + 40, "internal structure", size=17, anchor="ma")


def part(x, y, w, h, name, dy=4):
    c.rect(x, y, w, h)
    icon(x + w - 24, y + 7)
    c.text(x + w / 2 - 4, y + h / 2 + dy, ":" + name, "b", anchor="mm")


def ball(x, y):
    c.lollipop(x, y, "", r=7)


def right_required(x1, border, y, xs):
    """Порт части -> гнездо -> порт подсистемы -> гнездо требуемого интерфейса."""
    m = (x1 + border) / 2
    c.path([(x1, y), (m - 5, y)])
    c.socket(m + 5, y, r=10, open_to="right")
    c.path([(m + 5, y), (border, y)])
    c.path([(border, y), (xs - 10, y)])
    c.socket(xs, y, r=10, open_to="right")
    c.port(x1, y)
    c.port(border, y)


def left_provided(xb, border, x1, y):
    """Предоставляемый интерфейс -> порт подсистемы -> леденец части -> порт части."""
    c.path([(xb, y), (border, y)])
    c.path([(border, y), (x1, y)])
    ball(xb, y)
    ball((border + x1) / 2, y)
    c.port(border, y)
    c.port(x1, y)


def name(x, y, t, a="mb"):
    c.label(x, y, t, anchor=a, bg=False, size=17)


subsystem(170, 20, 400, 750, "Представление (UI)")
subsystem(900, 20, 400, 170, "Хранение данных")
subsystem(900, 220, 400, 550, "Модель (Core)")
part(260, 95, 210, 270, "MainWindow")
part(260, 470, 210, 80, "Dialogs")
part(260, 660, 210, 80, "Theme")
part(1000, 95, 200, 75, "CsvStorage")
part(1000, 290, 200, 130, "PersonnelRepository", 35)
part(1000, 500, 200, 70, "Rules")
part(1000, 660, 200, 80, "Models")

# MainWindow -> CsvStorage, PersonnelRepository; Dialogs -> Rules
for y, t, x1 in ((135, "StoreRecords", 470), (320, "ManagePersonnel", 470), (525, "MedicalRules", 470)):
    right_required(x1, 570, y, 640)
    c.path([(640, y), (813, y)], dash=True, end="open")
    left_provided(820, 900, 1000, y)
    name(820, y - 12, t)

# IRepositoryListener: предоставляет MainWindow, требует PersonnelRepository
# соединение идёт навстречу остальным
y = 350
c.path([(470, y), (650, y)])
ball(520, y); ball(650, y); c.port(470, y); c.port(570, y)
c.path([(1000, y), (955, y)]); c.socket(945, y, r=10, open_to="left"); c.path([(945, y), (900, y)])
c.path([(900, y), (800, y)]); c.socket(790, y, r=10, open_to="left")
c.port(1000, y); c.port(900, y)
c.path([(790, y), (657, y)], dash=True, end="open")
name(650, y + 12, "IRepositoryListener", "mt")


def assembly(x, y1, y2, t):
    """Сборочный соединитель: верхняя часть требует, нижняя предоставляет."""
    m = (y1 + y2) / 2
    c.path([(x, y1), (x, m - 12)])
    c.socket(x, m, r=12, open_to="down")
    c.path([(x, m), (x, y2)])
    ball(x, m)
    c.port(x, y1)
    c.port(x, y2)
    name(x + 18, m, t, "lm")


assembly(365, 365, 470, "EditRecord")
assembly(365, 550, 660, "DrawControls")
assembly(1100, 420, 500, "MedicalRules")
assembly(1100, 570, 660, "RecordData")

# внешние интерфейсы: Win32 API и пользователь
c.path([(260, 700), (220, 700)]); c.socket(210, 700, r=10, open_to="left"); c.path([(210, 700), (170, 700)])
c.path([(170, 700), (115, 700)]); c.socket(105, 700, r=10, open_to="left")
c.port(260, 700); c.port(170, 700)
name(85, 682, "Win32 API")
c.path([(75, 200), (170, 200)]); c.path([(170, 200), (260, 200)])
ball(75, 200); ball(215, 200); c.port(170, 200); c.port(260, 200)
name(80, 188, "UserCommands")

# CsvStorage требует данные учётных карточек от Models
c.path([(1200, 135), (1245, 135)]); c.socket(1255, 135, r=10, open_to="right"); c.path([(1255, 135), (1300, 135)])
c.path([(1300, 135), (1335, 135)]); c.socket(1345, 135, r=10, open_to="right")
c.port(1200, 135); c.port(1300, 135)
c.path([(1200, 700), (1340, 700)])
ball(1250, 700); ball(1340, 700); c.port(1200, 700); c.port(1300, 700)
c.path([(1345, 135), (1390, 135), (1390, 700), (1347, 700)], dash=True, end="open")
name(1352, 715, "RecordData", "mt")

c.save(sys.argv[1] if len(sys.argv) > 1 else "component.png")
