# -*- coding: utf-8 -*-
"""Структура GUI по модели ui-model.sysml, нотация SysML v2 (srs/mockups/ui-structure.png)."""
import sys
from umldraw import Canvas

c = Canvas(1310, 630, size=14)
lbl = lambda x, y, t, a="mm": c.label(x, y, t, anchor=a, bg=False, size=12)

def part(x, y, name, parts, w=None):
    return c.classbox(x, y, w, name, [], parts, stereo="part def")

cx = lambda b, f=0.5: b[0] + b[2] * f
bot = lambda b: b[1] + b[3]

WIN = c.classbox(600, 20, None, "Window", ["title : String", "width : Integer", "height : Integer"], [],
                 stereo="part def")
MW = part(20, 230, "MainWindow", ["part header : Label", "part addButton, editButton,", "    deleteButton : Button",
                                   "part sendButton, vvkButton,", "    assignButton : Button",
                                   "part removeButton, statsButton : Button", "part searchField : TextField",
                                   "part categoryFilter, statusFilter : ComboBox",
                                   "part personnelTable : Table", "part details : Label"])
PC = part(440, 230, "PersonCard", ["part lastName, firstName : TextField", "part middleName : TextField",
                                    "part birthDate : TextField", "part address, phone : TextField",
                                    "part notes : TextField", "part save, cancel : Button"])
VF = part(800, 230, "VvkForm", ["part conclusions : ComboBox[7]", "part summary : Label",
                                 "part save, cancel : Button"])
SF = part(1110, 230, "ServiceForm", ["part category : Label", "part services : Table",
                                      "part reason : Label", "part assign, cancel : Button"])

# Специализация :> Window (общая шина)
busy = 190
for b in (MW, PC, VF, SF):
    c.path([(cx(b), b[1]), (cx(b), busy)])
c.path([(cx(MW), busy), (cx(SF), busy)])
c.path([(cx(WIN), busy), (cx(WIN), bot(WIN))], end="tri")
lbl(cx(WIN) + 8, (busy + bot(WIN)) / 2, ":>", "lm")

# connect: кнопки главного окна -> диалоги
cy = 600
c.path([(cx(MW), bot(MW)), (cx(MW), cy), (cx(SF), cy)], dash=True)
for b, t in ((PC, "addButton, editButton"), (VF, "vvkButton"), (SF, "assignButton")):
    c.path([(cx(b), cy), (cx(b), bot(b))], dash=True, end="open")
    lbl(cx(b) + 8, cy - 40, "«connect»\n" + t, "lm")

c.save(sys.argv[1] if len(sys.argv) > 1 else "ui-structure.png")
print([round(v) for v in MW], [round(v) for v in PC], [round(v) for v in VF], [round(v) for v in SF], [round(v) for v in WIN])
