"""Medicine reminder board for its battery case. x and y are the case's own (as in case.part.txt)."""
from boardkit import Board, run
Y = 53.8   # middle of the radio boards
b = Board("medicine_reminder", "Medicine reminder board",
          outline=[(-32.1, 41.9), (-31.2, 41.9, .3), (-31.2, 44.0), (-25.2, 44.0), (-25.2, 41.9, .5), (32.1, 41.9), (32.1, 48.8), (38.4, 48.8), (38.4, 65.6), (-38.4, 65.6), (-38.4, 48.8), (-32.1, 48.8)],
          radius=0.6, holes=[(35.5, 57.0, 2.2), (-35.6, 51.1, 2.2), (-9.0, 44.2, 2.2)],
          texts=[("-", -31.4, 46.6, {}), ("+", -24.2, 46.6, {})],
          notes=["Pins as in medicine_reminder.ino: D0 light, D6 buzzer, D7 lid contact."])
b.core(xiao=(4.0, Y), wio=(22.6, Y), rot=0, d0="LIGHT", d6="BUZZER", d7="LID")
b.battery(plug=(-19.6, 46.2), fet=(19.1, Y + 7.2), res=(23.9, Y + 7.2))
b.radio_caps(c10u=(19.1, Y + 3.4), c100n=(23.9, Y + 3.4))
B = "Lid contact"
b.jst("J2", "XH", 2, "LID", {1: "LID_IN", 2: "GND"}, (-17.0, 60.6), 0, None, B)
b.res("R2", "1k", {1: "LID", 2: "LID_IN"}, (-9.4, 60.6), 0, block=B)
B = "Buzzer"
b.res("R3", "470", {1: "BUZZER", 2: "BUZZ"}, (-9.4, 56.4), 0, block=B)
b.add("BZ1", "Device:Buzzer", "Buzzer_Beeper:Buzzer_TDK_PS1240P02BT_D12.2mm_H6.5mm", "PS1240", {1: "BUZZ", 2: "GND"}, (-30.5, 58.0), 0, "PS1240P02BT", "Passive piezo buzzer TDK PS1240, 12.2 mm", B)
B = "Light in the case's lid"
b.res("R4", "470", {1: "LIGHT", 2: "LED"}, (-9.4, 52.2), 0, block=B)
b.add("D1", "Device:LED", "LED_THT:LED_D3.0mm", "amber 3 mm", {1: "GND", 2: "LED"}, (-29.27, 47.6), 0, "LED 3 mm amber", "Amber LED 3 mm, on long legs up to the lid", B)
run(b)
# The buzzer's drawing with its legs cut to 2 mm below the board, as the assembly steps say. Uncut legs reach the case's floor.
import pathlib
f = pathlib.Path(__file__).parent / "medicine_reminder.kicad_pcb"
if f.exists():
    t = f.read_text(); i = t.find("/Buzzer_Beeper.3dshapes/")
    if i > 0:
        a = t.rfind('"', 0, i) + 1; f.write_text(t[:a] + "${KIPRJMOD}/models/PS1240_legs_cut.step" + t[t.index('"', i):])
