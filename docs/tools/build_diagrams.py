# -*- coding: utf-8 -*-
"""Сборка всех диаграмм проекта: python docs/tools/build_diagrams.py"""
import os, subprocess, sys
here = os.path.dirname(os.path.abspath(__file__))
root = os.path.dirname(os.path.dirname(here))
jobs = [("draw_usecase.py", "sdd/diagrams/use-case.png"), ("draw_activity.py", "sdd/diagrams/activity-vvk.png"),
        ("draw_state.py", "sdd/diagrams/state-record.png"), ("draw_sequence.py", "sdd/diagrams/sequence-vvk.png"),
        ("draw_class.py", "sdd/diagrams/class.png"), ("draw_component.py", "sdd/diagrams/component.png"),
        ("draw_deployment.py", "sdd/diagrams/deployment.png"),
        ("draw_ui_structure.py", "srs/mockups/ui-structure.png"), ("draw_gantt.py", "docs/plan")]
for script, out in jobs:
    subprocess.run([sys.executable, os.path.join(here, script), os.path.join(root, out)], cwd=here, check=True)
    print("ok", out)
