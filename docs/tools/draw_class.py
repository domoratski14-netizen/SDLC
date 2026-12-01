# -*- coding: utf-8 -*-
"""Диаграмма классов (sdd/diagrams/class.png)."""
import sys
from umldraw import Canvas

MODE = sys.argv[2] if len(sys.argv) > 2 else "ui"
DY = 0 if MODE == "ui" else -630
c = Canvas(1420, 780, size=14) if MODE == "ui" else Canvas(1660, 970, size=14)

def cls(x, y, name, attrs=(), ops=(), stereo=None, abstract=False, static=False, w=None, compact=False,
        h=None):
    """compact — класс со скрытыми секциями атрибутов и операций (только имя)."""
    b = _cls(x, y + DY, name, attrs, ops, stereo, abstract, static, w, compact, h)
    return (b[0], b[1] - DY, b[2], b[3])

def _cls(x, y, name, attrs, ops, stereo, abstract, static, w, compact, h):
    if compact:
        lh = c.size * 1.25
        h = h or (2 if stereo else 1) * lh + 14
        w = w or c.class_size(name, (), (), stereo)[0] + 20
        c.rect(x, y, w, h)
        ty = y + 7
        if stereo:
            c.text(x + w / 2, ty, "«" + stereo + "»", "r", c.size - 1, anchor="ma")
            ty += lh
        c.text(x + w / 2, ty + (h - lh - 14) / 2, name, "b", anchor="ma")
        return (x, y, w, h)
    return c.classbox(x, y, w, name, attrs, ops, stereo, abstract, static_ops=ops if static else ())

_path = c.path
def P(pts, **kw):
    _path([(x, y + DY) for x, y in pts], **kw)
_label = c.label
def L(x, y, t, a="mm"):
    _label(x, y + DY, t, anchor=a, bg=False, size=12)

def cx(b, f=0.5): return b[0] + b[2] * f
def top(b): return b[1]
def bot(b): return b[1] + b[3]
def lft(b): return b[0]
def rgt(b): return b[0] + b[2]
lbl = lambda x, y, t, a="mm": L(x, y, t, a)

if MODE == "ui":
    # ---------- Уровень 0: базовый класс диалогов ----------
    MD = cls(560, 20, "ModalDialog", ["# hwnd_ : HWND"],
             ["+ run(owner : HWND, title : wchar_t*, w : int, h : int) : bool",
              "~# onCreate() : void", "~# onCommand(id : int, code : int) : void",
              "# close(accepted : bool) : void"], abstract=True)

    # ---------- Уровень 1: представление ----------
    MW = cls(30, 250, "MainWindow",
             ["- repo_ : PersonnelRepository&", "- storage_ : CsvStorage&", "- hwnd_ : HWND", "- list_ : HWND"],
             ["+ create(inst : HINSTANCE, show : int) : bool", "+ onRepositoryChanged() : void",
              "- refreshList() : void", "- updateButtons() : void", "- onAdd() : void",
              "- onVvk() : void", "- onAssign() : void", "- onStatistics() : void"])
    PD = cls(430, 250, "PersonDialog", ["- c_ : Conscript&"],
             ["+ show(owner : HWND, isNew : bool) : bool", "- validateAndSave() : bool"])
    VD = cls(790, 250, "VvkDialog", ["- c_ : Conscript&", "- results_ : vector<SpecialistResult>"],
             ["+ show(owner : HWND) : bool", "+ results() : vector<SpecialistResult>"])
    SD = cls(1150, 250, "ServiceDialog", ["- c_ : const Conscript&", "- options_ : vector<ServiceOption>"],
             ["+ show(owner : HWND) : bool", "+ selected() : wstring"])

    # обобщение диалогов -> ModalDialog (общая шина)
    busy = 215
    for b in (PD, VD, SD):
        P([(cx(b), top(b)), (cx(b), busy)])
    P([(cx(PD), busy), (cx(SD), busy)])
    P([(cx(MD), busy), (cx(MD), bot(MD))], end="tri")

    # «create»: MainWindow -> диалоги (шина под диалогами)
    cy = 430
    P([(rgt(MW), cy), (cx(SD), cy)], dash=True)
    for b in (PD, VD, SD):
        P([(cx(b), cy), (cx(b), bot(b))], dash=True, end="open")
    lbl(rgt(MW) + 40, cy - 3, "«create»", "mb")

    IRL = cls(30, 650, "IRepositoryListener", [], ["~+ onRepositoryChanged() : void"], stereo="interface")
    REP = cls(430, 650, "PersonnelRepository", compact=True, h=90)
    CSV = cls(1150, 650, "CsvStorage", compact=True, h=60)
    # MainWindow реализует IRepositoryListener
    P([(cx(IRL), bot(MW)), (cx(IRL), top(IRL))], dash=True, end="tri")
    # MainWindow -> PersonnelRepository
    P([(rgt(MW) - 30, bot(MW)), (rgt(MW) - 30, 672), (lft(REP), 672)], end="open")
    lbl(lft(REP) - 6, 668, "repo_", "rb")
    # PersonnelRepository o-- IRepositoryListener
    P([(lft(REP), 712), (rgt(IRL), 712)], start="dia", end="open")
    lbl(rgt(IRL) + 6, 708, "0..*", "lb")
    # MainWindow -> CsvStorage
    P([(rgt(MW), 470), (cx(CSV), 470), (cx(CSV), top(CSV))], end="open")
    lbl(cx(CSV) + 6, 560, "storage_", "lm")

else:
    # ---------- Уровень 2: модель ----------
    IRL = cls(30, 650, "IRepositoryListener", [], ["~+ onRepositoryChanged() : void"], stereo="interface")
    REP = cls(430, 650, "PersonnelRepository",
              ["- items_ : vector<Conscript>", "- listeners_ : vector<IRepositoryListener*>", "- nextId_ : int"],
              ["+ addListener(l : IRepositoryListener*) : void", "+ add(c : Conscript) : int",
               "+ update(c : Conscript) : bool", "+ remove(id : int) : bool", "+ findById(id : int) : Conscript*",
               "+ sendToVvk(id : int) : bool",
               "+ saveVvkResults(id : int, results : vector<SpecialistResult>) : bool",
               "+ assignService(id : int, service : wstring) : bool", "+ removeFromRegister(id : int) : bool",
               "+ query(f : Filter) : vector<const Conscript*>", "+ replaceAll(items : vector<Conscript>) : void",
               "+ countByCategory() : map<FitnessCategory, int>", "+ countByStatus() : map<AccountStatus, int>",
               "- notify() : void"])
    CSV = cls(1150, 650, "CsvStorage", ["- path_ : wstring"],
              ["+ load(out : vector<Conscript>&) : bool", "+ save(items : vector<Conscript>) : bool",
               "+ path() : wstring", "+ demoData() : vector<Conscript>"])
    FLT = cls(30, 880, "Filter", ["+ text : wstring", "+ category : int", "+ status : int"], [], stereo="struct")

    # PersonnelRepository o-- IRepositoryListener
    P([(lft(REP), 712), (rgt(IRL), 712)], start="dia", end="open")
    lbl(rgt(IRL) + 6, 708, "0..*", "lb")
    # Repo ..> Filter
    P([(lft(REP), 930), (rgt(FLT), 930)], dash=True, end="open")
    # ---------- Уровень 3: правила и данные ----------
    MB = cls(30, 1110, "MedicalBoard", [],
             ["+ specialists() : vector<wstring>",
              "+ finalCategory(results : vector<SpecialistResult>) : FitnessCategory",
              "+ isComplete(results : vector<SpecialistResult>) : bool",
              "+ categoryLetter(c : FitnessCategory) : wstring",
              "+ categoryName(c : FitnessCategory) : wstring",
              "+ emptyResults() : vector<SpecialistResult>"], stereo="utility", static=True)
    SA = cls(600, 1110, "ServiceAssignment", [],
             ["+ allServices() : vector<wstring>", "+ recommend(c : Conscript) : vector<ServiceOption>",
              "+ decisionText(c : FitnessCategory) : wstring", "+ canAssign(c : Conscript) : bool"],
             stereo="utility", static=True)
    SO = cls(640, 1370, "ServiceOption", ["+ name : wstring", "+ requirement : wstring"], [], stereo="struct")
    VAL = cls(30, 1400, "Validator", [],
              ["+ isValidDate(text : wstring, d : int&, m : int&, y : int&) : bool",
               "+ isValidName(text : wstring) : bool", "+ trim(text : wstring) : wstring"],
              stereo="utility", static=True)
    CON = cls(1060, 1060, "Conscript",
              ["+ id : int", "+ lastName, firstName, middleName : wstring", "+ birthDate : wstring",
               "+ address, phone, notes : wstring", "+ status : AccountStatus", "+ category : FitnessCategory",
               "+ vvkDate : wstring", "+ service : wstring", "+ results : vector<SpecialistResult>"],
              ["+ fullName() : wstring", "+ age(day : int, month : int, year : int) : int"])
    SR = cls(1090, 1480, "SpecialistResult", ["+ specialist : wstring", "+ category : FitnessCategory"], [],
             stereo="struct")
    AS = cls(1500, 1060, "AccountStatus",
             ["Registered", "SentToVvk", "Examination", "Assessed", "Removed", "Assigned"], [],
             stereo="enumeration")
    FC = cls(1500, 1330, "FitnessCategory", ["None", "A", "B", "V", "G", "D"], [], stereo="enumeration")

    # Repo ..> MedicalBoard, ServiceAssignment
    P([(560, bot(REP)), (560, 1070), (cx(MB), 1070), (cx(MB), top(MB))], dash=True, end="open")
    P([(cx(SA), bot(REP)), (cx(SA), top(SA))], dash=True, end="open")
    # Repo o-- Conscript
    P([(rgt(REP) - 40, bot(REP)), (rgt(REP) - 40, 1030), (cx(CON, 0.3), 1030), (cx(CON, 0.3), top(CON))],
           start="dia", end="open")
    lbl(cx(CON, 0.3) + 6, 1050, "0..*", "lm")
    # CsvStorage ..> Conscript
    P([(cx(CON, 0.75), bot(CSV)), (cx(CON, 0.75), top(CON))], dash=True, end="open")
    # ServiceAssignment ..> ServiceOption
    P([(cx(SO), bot(SA)), (cx(SO), top(SO))], dash=True, end="open")
    # Conscript *-- SpecialistResult
    P([(cx(SR), bot(CON)), (cx(SR), top(SR))], start="fdia", end="open")
    lbl(cx(SR) + 6, top(SR) - 14, "0..7", "lm")
    # Conscript -> enums
    P([(rgt(CON), 1120), (lft(AS), 1120)], end="open")
    P([(rgt(CON), 1270), (1440, 1270), (1440, 1390), (lft(FC), 1390)], end="open")


c.save(sys.argv[1] if len(sys.argv) > 1 else "class.png")
