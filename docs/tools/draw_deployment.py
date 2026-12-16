# -*- coding: utf-8 -*-
"""Диаграмма развёртывания (sdd/diagrams/deployment.png).

Показаны узлы и среда выполнения, состав каталога поставки и отношения
«manifest» между исполняемым файлом и компонентами системы.
"""
import sys
from umldraw import Canvas

c = Canvas(1330, 800, size=17)
lbl = lambda x, y, t, a="mm": c.label(x, y, t, anchor=a, bg=False, size=16)


def folder(x, y, w, h, name):
    tw = c.tw("«folder» ")[0] + c.tw(name, "b")[0]
    c.rect(x, y, tw + 24, 28)
    c.text(x + 10, y + 6, "«folder» ")
    c.text(x + 10 + c.tw("«folder» ")[0] + 4, y + 6, name, "b")
    c.rect(x, y + 28, w, h - 28)


def file(x, y, w, h, stereo, name):
    c.rect(x, y, w, h)
    c.text(x + w / 2, y + 9, "«" + stereo + "»", anchor="ma")
    c.text(x + w / 2, y + 29, name, "b", anchor="ma")


def comp(x, y, w, h, name):
    c.rect(x, y, w, h)
    ix, iy = x + w - 26, y + 8
    c.rect(ix, iy, 16, 20, width=1)
    c.rect(ix - 5, iy + 4, 10, 4, width=1)
    c.rect(ix - 5, iy + 12, 10, 4, width=1)
    c.text(x + w / 2 - 6, y + 24, "«component»", anchor="ma")
    c.text(x + w / 2 - 6, y + 45, name, "b", anchor="ma")


c.node(20, 10, 960, 500, ["Рабочая станция сотрудника военкомата", "«device» ПЭВМ x86-64, 4 ГБ ОЗУ"])
c.node(45, 85, 620, 400, ["Windows 10/11 x64", "«execution environment»"])
file(430, 160, 190, 60, "library", "Win32 API")
folder(70, 260, 560, 190, "Военкомат_приложение")
file(88, 340, 135, 60, "file", "README.txt")
file(240, 340, 135, 60, "file", "personnel.csv")
file(450, 340, 160, 60, "executable", "Voenkomat.exe")
c.path([(450, 370), (375, 370)], dash=True, end="open")
lbl(414, 366, "«use»", "mb")
c.path([(530, 340), (530, 220)], dash=True, end="open")
lbl(538, 243, "«use»", "lm")

c.node(740, 130, 205, 80, ["Монитор", "«device»"])
c.node(740, 310, 205, 80, ["Клавиатура, мышь", "«device»"])
c.path([(665, 177), (740, 177)])
lbl(706, 173, "HDMI", "mb")
c.path([(665, 357), (740, 357)])
lbl(706, 353, "USB", "mb")

# внешние узлы
c.node(1070, 60, 235, 160, ["Файловый сервер", "«device»"])
file(1090, 135, 195, 60, "file", "personnel_копия.csv")
c.path([(980, 100), (1070, 100)])
lbl(1030, 96, "SMB", "mb")
c.node(1070, 300, 235, 160, ["Сервер GitHub", "«device»"])
file(1090, 375, 195, 60, "artifact", "репозиторий SDLC")
c.path([(980, 340), (1070, 340)])
lbl(1030, 336, "SSH", "mb")

# «manifest»: исполняемый файл реализует компоненты
comp(120, 670, 230, 80, "Представление")
comp(530, 670, 230, 80, "Модель")
comp(940, 670, 230, 80, "Хранение данных")
for x0, x1, yb in ((490, 235, 590), (530, 645, 590), (570, 1055, 545)):
    c.path([(x0, 400), (x0, yb), (x1, yb), (x1, 670)], dash=True, end="open")
    lbl(x1 + 8, 635, "«manifest»", "lm")


def link(x1, x2, y, t):
    m = (x1 + x2) / 2
    c.path([(x1, y), (m - 13, y)])
    c.path([(m, y), (x2, y)])
    c.lollipop(m, y, "", r=7)
    c.socket(m, y, r=13, open_to="right")
    c.port(x1, y)
    c.port(x2, y)
    lbl(m, y + 18, t, "mt")


link(350, 530, 710, "ManagePersonnel")
# Представление требует сохранение картотеки
c.path([(235, 750), (235, 775), (637, 775)])
c.socket(650, 775, r=13, open_to="right")
c.path([(650, 775), (1055, 775), (1055, 750)])
c.lollipop(650, 775, "", r=7)
c.port(235, 750)
c.port(1055, 750)
lbl(760, 771, "StoreRecords", "mb")

c.save(sys.argv[1] if len(sys.argv) > 1 else "deployment.png")
