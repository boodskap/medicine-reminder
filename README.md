# Medicine Reminder

A medicine box that reminds you when it was not opened. It beeps and flashes at the box, and can tell the family through a home receiver. You can print and build it yourself.

| Closed | Open | Battery pack tipped out to charge |
|---|---|---|
| ![The closed medicine box with its battery case in front](docs/images/closed.png) | ![The medicine box with its lid open, showing two lanes](docs/images/open.png) | ![The battery pack tipped out of its case](docs/images/pack_out.png) |

It is 84 mm wide, 226 mm long and 44 mm tall. The open lid lies on the table behind the box, so leave about 16 cm free there. The box inside is 77 × 124 × 38 mm, enough for two stacks of tablet strips.

![Top and bottom of the circuit board](docs/images/pcb.png)

![The board with the radio boards on it](docs/images/pcb_assembled.png)

> [!CAUTION]
> **This is a convenience, not a medical device.**
> - It can miss an opening, and it can fail to remind.
> - An opened box does not prove that a medicine was taken, or that it was the right one.
> - Do not take a medicine only because the box beeps. Follow what your doctor or the leaflet says about a missed dose, so that nobody takes it twice.
> - Do not rely on it for a medicine where a missed or a double dose is dangerous.
> - The box is **not child-resistant**. Keep it where children can't reach it.

> [!NOTE]
> This is an open-source prototype, shared for you to build, learn from and improve. The programs are tested on a computer, and trying them on real boards is the next step. Please review the design for your own needs and use it at your own discretion. If you build one, we'd love to hear how it goes.

## What it does

- **Reminds at the box,** with beeps every ten minutes for two hours, and a small flash until it is opened. This works without the receiver.
- **Tells the family,** if you like. It reports to the [LoRa Receiver](https://github.com/boodskap/lora-receiver), which can pass the readings on to [Boodskap](https://boodskap.io), an IoT platform, or to a LoRaWAN gateway.
- **Warns when the lid was left open,** because the next opening can't be seen then.
- **Runs for over a year on one charge,** by our calculation. The battery pack snaps out and charges from a USB charger. [More below](#battery).

```mermaid
flowchart LR
  L[Magnet in the lid] --> S[Medicine box]
  S --> W[Beep and light at the box]
  S -- LoRa --> R[Home receiver]
  S -- LoRaWAN --> G[Gateway and network server]
  R -- home Wi-Fi --> B[Boodskap]
  G --> B
```

## How it fits together

![Cutaway of the medicine box on a table, with the magnet in its lid above the contact](docs/images/cutaway.png)

![Exploded view of the medicine box with every part named](docs/images/exploded.png)

The pictures are drawn from the 3D model. Small details on the bought boards are simplified, and wires and small screws are left out.

## How it decides

The box has no clock. It measures the time since the lid was last opened, and reminds when that passes the setting `expected_hours`. Choose a little more than the longest usual gap between two doses:

| Medicine | Longest usual gap | `expected_hours` |
|---|---|---|
| Once a day | 24 hours | **26** (first value) |
| Twice a day, at 8 and 20 | 12 hours | 14 |
| Three times a day, at 8, 14 and 20 | 12 hours, over the night | 14 |

With three doses a day, a missed midday dose is therefore only noticed late in the evening. The box suits one or two doses a day best.

Every opening starts the wait again, also one by somebody who only looks inside or fills it up.

## Parts and cost

About **₹2,550** for one box, before delivery. Prices were on Indian shops' pages in December 2026, and those marked "est." are our estimates. The home receiver is separate and costs about ₹3,100. One receiver serves all your sensors.

| Part | About ₹ |
|---|---|
| Seeed XIAO nRF52840 with Wio-SX1262 radio and antenna, sold as a kit ([Robocraze](https://robocraze.com/products/seeed-studio-xiao-nrf52840-module-wio-sx1262-kit-for-meshtastic)) | 1,519 |
| MC-38 magnetic contact with its magnet ([Robocraze](https://robocraze.com/products/mc-38-wired-magnetic-house-security-alarm-sensor-for-door-and-windows)) | 32 |
| Passive piezo buzzer TDK PS1240, 12.2 mm ([DigiKey India](https://www.digikey.in/en/products/detail/tdk-corporation/PS1240P02BT/935930)) | 53 |
| Amber LED, 3 mm | 13 (est.) |
| LiPo cell 103450, 3.7 V 1800 mAh, with protection board, at most 50.5 mm long over everything ([Probots](https://probots.co.in/3-7v-1800mah-lipo-battery-103450-open-ended.html)) | 339 |
| TP4056 charger board, USB-C, with protection: B+, B−, OUT+ and OUT− pads ([Robocraze](https://robocraze.com/products/tp4056-battery-charger-c-type-module-with-protection-1)). Or our own [board with a temperature sensor](https://github.com/boodskap/lora-receiver/tree/main/hardware/battery-pack-pcb), which stops charging when the cell is too hot or cold. Nobody has made or tested that one yet | 18 |
| Magnetic spring contact pair, 2-pin ([Probots](https://probots.co.in/2p-magnetic-spring-loaded-pogo-pin-male-female-connector-socket-2-54-mm-pitch-dip.html)) | 149 |
| Resistors: two of 470 Ω, one of 1 kΩ | 6 (est.) |
| Screws: M2.5 × 8 mm, 3 pan head and 6 countersunk; M2.5 × 12 mm with a hex socket head, 4; M3 × 25 mm with locknut, 2 | 45 (est.) |
| About 250 g of PETG filament | 280 (est.) |
| Wire, heat-shrink tube, foam tape, epoxy, rubber feet | 100 (est.) |

> **The battery cell's length:** ask the shop for it or measure it before you buy several: many are 51 to 54 mm and do not fit. Never press, bend or fold a cell to make it fit. If yours is longer, take type 103048 (48 x 30 x 10 mm, about 1500 mAh) or 103040 (40 x 30 x 10 mm, 1200 mAh), also with a protection board. The battery then lasts about a sixth or a third less.

## Printing

> [!TIP]
> Measure the magnetic contact, the buzzer, the spring contacts, the charger board and the battery cell before you print. Their sellers do not state every size. If yours differ, change `switch_l`, `switch_w`, `contact_l` and `contact_w` in [`case.part.txt`](hardware/source/case.part.txt), `magnet_l`, `magnet_w` and `magnet_h` in [`box_lid.part.txt`](hardware/source/box_lid.part.txt), and `board_l` in [`pack.part.txt`](hardware/source/pack.part.txt). The pack is made for a cell of 50 × 34 × 10 mm and leaves about 2 mm above it, because these cells vary and swell a little with age. Do not press in a larger one.

Use PETG with 4 walls and 0.2 mm layers. Print the box lid, the magnet cover and the divider solid (100% infill), the pack's cover with 60%, and the rest with 25 to 30%. The 3MF files carry these settings, the STL files do not. Nothing should need supports, and the files already lie the right way up. PLA is not a good choice, because the charger gets warm and the latch bends often.

| File in [`hardware/stl`](hardware/stl) | What it is |
|---|---|
| `box.stl`, `box_lid.stl` | The medicine box and its lid |
| `magnet_cover.stl` | Closes the magnet into the lid |
| `divider.stl` | Makes two lanes, for example morning and evening. Leave it out if you like |
| `case.stl`, `case_lid.stl` | The battery case in front |
| `pack_shell.stl`, `pack_cover.stl` | The snap-out battery pack. Print a second set for a spare pack |

Print one of each, but **print the pack first and try its latch in the case**. The two 3MF files in [`hardware`](hardware) hold all of them on two plates for a bed of 220 × 220 mm, and [`medicine_reminder.step`](hardware/medicine_reminder.step) is for changing them in a CAD program.

## Wiring

### First, cut one pin

**Do this before you join the XIAO and the radio board.** The radio board has a 10 kΩ resistor from D0 to 3V3 and a small button from D0 to GND, and this design uses D0 for the light. With the pin left in, about 0.33 mA flows through that resistor day and night, and the battery lasts four or five months instead of 19.

1. Cut the XIAO's D0 pin flush with its black strip, so that it cannot enter the radio board. D0 is the first pin on the left with the USB socket at the top. If the strip is not soldered on yet, pull that one pin out of it instead.
2. Join the two boards. With no battery and no USB cable connected, and nothing wired to D0 yet, measure between D0 and 3V3 on the XIAO. The meter must **not** show about 10 kΩ. If it does, the pin still touches.
3. Solder the light's wire to D0 on the XIAO itself.

We found this in the board maker's own drawings and have not measured it on real boards.

### Then wire the rest

![Wiring diagram with every part named, and the D0 pin marked for cutting](docs/images/wiring.png)

| From | To |
|---|---|
| Battery pack +, − | XIAO BAT+, BAT− pads |
| Lid contact, one wire | D7 through 1 kΩ |
| Lid contact, other wire | GND |
| Buzzer, one leg | D6 through 470 Ω |
| Buzzer, other leg | GND |
| LED, long leg | D0 on the XIAO, pin cut, through 470 Ω |
| LED, short leg | GND |

The radio board uses D1 to D5 and D8 to D10, so leave those free. The BAT pads are under the XIAO: solder that lead before you join the boards. To print the diagram, use the [PDF](docs/wiring_diagram.pdf).

The contact has to be closed while its magnet is near. Sellers call this type normally closed (NC) or normally open (NO), so check yours with a meter: it should beep with the magnet beside it, and be silent without.

## Circuit board

The pictures of the board are [at the top of this page](#medicine-reminder).

The board replaces the wiring above, except for the battery pack. The radio boards are the same bought ones, and the program does not change. The pictures of the radio boards are simplified.

> [!IMPORTANT]
> This board has been designed and checked on a computer only. Nobody has made or tested one. Have someone qualified review it before you order it.

**Try its shape on paper first.** Print the [paper template](hardware/pcb/fabrication/medicine_reminder_paper_template.pdf) on A4 at 100 % ("Actual size"), check its rulers, stick it on card, cut it out and lay it in the printed case. It shows the outline, the screw holes and the height, not the circuit.

**To order it,** send [`medicine_reminder_gerbers.zip`](hardware/pcb/fabrication/medicine_reminder_gerbers.zip) to a board maker: 2 layers, 1.6 mm, lead-free finish. The [parts list](hardware/pcb/fabrication/medicine_reminder_parts_list.csv), the [schematic](hardware/pcb/fabrication/medicine_reminder_schematic.pdf) and the [assembly drawing](hardware/pcb/fabrication/medicine_reminder_assembly_drawing.pdf) are beside it, and [`hardware/pcb`](hardware/pcb) opens in KiCad 9. The board and its parts are not in the cost above.

**What differs from the wiring**

- The D0 pin needs no cut here, because the board does not join D0 to the radio board. Never plug the radio board straight onto this XIAO.
- A transistor (Q1) keeps a reversed battery away from the XIAO. Check the polarity with a meter all the same.
- The buzzer sits on the board, just below the tube in the case lid. It may sound quieter than one glued into the lid.

**Building it**

1. Solder the small parts, then J1 and J2, then the buzzer. **Cut every leg below the board to 2 mm or less,** or the board does not fit the case.
2. Leave the LED for later. Solder a short stiff wire to each BAT pad under the XIAO, standing straight down. Put the XIAO on, with these wires through the two inner holes, plus to plus. Solder the 14 pins and the two wires, and cut them short.
3. Solder two 1 × 7 pin rows for the radio board. Plug it on **face down, with its button at the end marked BUTTON**. The wrong way round puts the supply on the wrong pins. Fit the antenna.
4. Check with a meter that BAT+ and GND, 3V3 and GND, and 5V and GND are not joined.
5. Power it from USB only, without the battery, and load the program.
6. Take USB off. Fix the board on its three posts with **M2 × 5 mm screws, no longer**, because longer ones come through the floor. Put the LED into its two holes with the long leg at +, slide it up until it sits in the hole of the closed case lid, then mark it, solder it and cut its legs.
7. Solder the spring half of the battery contacts to a lead with a 2-pin JST PH plug, for BATTERY, and the lid contact to a lead with a 2-pin JST XH plug, for LID. The two plugs do not fit each other's sockets. Finish all soldering before the battery comes near.
8. Check with a meter that plus of the pack meets + at BATTERY. Then plug it in, with USB off.

## Loading the firmware

The program loads from the Arduino IDE over USB-C. **Fit the antenna before you power the radio.**

1. In Preferences, add this board address: `https://files.seeedstudio.com/arduino/package_seeeduino_boards_index.json`
2. In Boards Manager, install **Seeed nRF52 Boards**. In Library Manager, install **RadioLib 8.0.0**.
3. Open `firmware/medicine_reminder`, choose **Seeed XIAO nRF52840**, and upload. If the port does not appear, press the reset button twice quickly.

**Then give it the key of your home.** Until then it speaks with a key that is published in this repository, so anybody could pose as your sensor. On the receiver's page, open **Add a sensor** and press **Show the line**. With the sensor on USB, open the Serial Monitor, with line ending "New Line", send that line, and close the Serial Monitor again. You can do this now, before you close the case.

The light on the XIAO blinks green once when the radio works, and red five times when it does not.

## Putting it together

First [cut the D0 pin](#first-cut-one-pin), then load the firmware and try everything on the table.

1. Glue the spring half of the battery contacts into the case's tower, with its wires led out through the opening.
2. Stand the box behind the case, and join them with the four M2.5 × 12 mm screws from inside the box. A short hex key reaches them. Pull them snug and no more, because they cut their own thread in the plastic.
3. Glue the buzzer into the tube under the case lid, right at the top, its opening on the sound holes, and the LED into its hole. Keep the glue out of the buzzer's opening.
4. Solder everything as in the wiring diagram, and insulate every joint. Finish all soldering before the battery comes near.
5. Stick the wired half of the contact onto the two pads with foam tape, a long side toward the medicine box. Stick in the radio. Keep the antenna flat along a side wall, away from the battery. Screw on the case lid with four countersunk screws.
6. Put the magnet into the lid's holder, close it with the magnet cover and two countersunk screws, and check that nothing rattles.
7. Fit the lid with the two M3 screws and locknuts. Tighten them only until the lid still falls shut by its own weight.
8. Wire the pack: cell red to B+, black to B−, OUT+ and OUT− to the flat half of the contacts. Keep the cell's bare wires apart all the time, and do not solder onto the cell itself.
9. **Before you glue the pack's contacts, check with a meter that plus meets plus, and that the magnets attract.** Let this half find its place on the other one, and then glue it. Screw on the pack's cover with the three pan head screws.
10. Put the pack's two tabs into the slots, and press the other end down until it clicks. Stick on the rubber feet.

**Check it before use.** Open and shut the lid ten times, and see that the receiver counts each one. Then set `expected_hours` to 1, wait for an hour, and listen for the beep. Set it back afterwards.

Keep medicines in their strips or bottles. The printed plastic was not tested for contact with loose tablets. The box is not airtight, so keep it away from damp, heat and sun, as the medicine's leaflet says.

## Setting it up

The reminder at the box works by itself. For messages, set up the [LoRa Receiver](https://github.com/boodskap/lora-receiver) and open its web page. The box has its own card there. Open the card's settings to give it a name.

It reports at once when the lid opens or shuts, when it was left open and when it is overdue, and otherwise every hour to show that it still works:

| Name | Meaning |
|---|---|
| `missed` | whether it was not opened in time. The receiver warns when this says yes |
| `open` | whether the lid is open |
| `left_open` | whether it has been open for too long. The receiver warns about this too |
| `count` | how often it was opened since the battery pack was put in |
| `battery_mv`, `battery_low` | its battery |

If the box stops reporting altogether, nobody is told that a medicine was missed. So look at its card now and then.

### Settings

| Name | First value | Meaning |
|---|---|---|
| `expected_hours` | 26 | Remind when it was not opened for this many hours, 1 to 72 |
| `door_delay_min` | 10 | Minutes until it warns about an open lid, 0 for no warning |
| `buzzer` | 1 | 0 for silent. The light still flashes |
| `period_s` | 3600 | Time between reports when nothing happens |

Change them on the receiver's web page, over LoRaWAN, or by USB: connect the XIAO, open the Arduino IDE's Serial Monitor with line ending "New Line", and type `help`. Closing the Serial Monitor starts the box again. A setting sent by radio arrives with the box's next report.

## Using a LoRaWAN gateway

You need a LoRaWAN gateway in range and a network server, such as The Things Stack or ChirpStack 4. The firmware is set to India's IN865 band.

1. Over USB, type `show` to see the DevEUI. Register it on your network server as an OTAA device, Class A, LoRaWAN 1.0.4 with regional parameters RP002-1.0.4, and then type:
   ```
   joineui 0000000000000000
   appkey  <the 32 digits from the network server>
   link lorawan
   ```
2. Paste [`lorawan/payload_formatter.js`](lorawan/payload_formatter.js) into the network server, for uplinks and downlinks.
3. To change a setting, send a downlink on port 1, such as `{"expected_hours": 14}`. `{"link": "receiver"}` goes back to the home receiver.

LoRaWAN allows only a little sending each hour, so some reports are late. A missed opening is sent again until the network has answered.

## Battery

**Expected life: about 19 months.** This is a calculation and not a measurement, from about 1500 usable mAh. **It needs the [cut D0 pin](#first-cut-one-pin):** without the cut, expect four or five months.

| Use | mAh a day |
|---|---|
| The cell's own loss | 1.5 |
| Sleeping, and looking at the lid twice a second | 0.7 |
| 24 hourly reports | 0.25 |
| Two openings, which make 4 reports | 0.05 |
| **Together** | **about 2.5** |

A light that flashes all day would add about 0.4. Sums like these tend to be hopeful, and a weak radio link shortens the life, so expect less until you have measured it. There is no solar panel, because medicines belong in the shade. To charge:

1. Press the button at the pack's end toward the pack, and lift that end out.
2. Plug a standard USB cable and charger into the pack. It takes two to three hours. Charge it away from the medicines, because it gets warm.
3. Tabs in first, then press the other end down until it clicks.

**The box does not remind while the pack is out,** and the wait starts again from zero when it goes back in. So charge it right after taking a medicine. `count` starts again too. When the battery is low, the receiver says so, and the box answers each opening with one long, low beep and a light. Charge it then: below 3.3 V it no longer reminds at all.

> [!WARNING]
> - Charge where you can see it, on a hard surface, at room temperature. The charger gets warm, so keep its slots open.
> - Do not carry a loose pack with keys or coins. Its contacts are live.
> - Some of these charger boards do not charge from a USB-C to USB-C cable. A USB-A to USB-C cable works.
> - Do not use a swollen, dented or unprotected cell.

## Limits

- **It sees the lid, not the medicine.** Anybody's opening counts, and an empty box counts as well.
- **Very short openings.** It looks twice a second, and not at all during the few seconds of a radio report. A shorter opening can be missed.
- **A lid that is almost shut.** The contact may see it as shut until the front edge is lifted by about 2 cm.
- **Carrying it.** Only its weight keeps the lid shut. It is made to stand on a table.
- **Hearing it.** The buzzer is small and its loudness has not been measured. It is meant for the same room.
- **No receiver, no message.** Messages need the receiver, its power and your internet.
- **Privacy.** The readings say something about a person's health and daily life. Ask that person before you share them. Readings to the home receiver are signed, so they cannot be forged without your key, but they are not encrypted. LoRaWAN encrypts them.
- **Radio rules.** The home link uses 865.4 MHz, in India's licence-exempt 865 to 868 MHz band. Other countries have other rules.

## Packaging

![The open box from above, with the medicine box and its parts in their thermocol pockets](docs/images/packaging_open.png)

A snug cardboard box, 280 x 135 x 95 mm inside, with pockets cut from flat thermocol (EPS) sheets. [`packaging`](packaging) has the cutting files, full-size paper patterns and a packing guide, with notes on sending the battery. It is a design: nothing has been cut or drop-tested yet.

## To make this a product

**Untested so far:** the print, the circuit board, the hinge, the snap fit and whether the pack's button lets go as calculated, the wiring, how far the lid opens before the contact sees it, the loudness, the radio range and the battery life. Drops were not simulated either.

**Simulated:** we ran the printed parts through a strength simulation, one part at a time, in PETG at 40 °C. A factor of 1 means that the part just breaks, and we aimed for at least 2. The tests are in [`hardware/source`](hardware/source).

| What somebody does | Load | Factor |
|---|---|---|
| Presses on the middle of the closed lid | 100 N | 2.3 |
| Leans on the open lid | 50 N | 2.6 |
| Pushes the lid's end sideways | 10 N | 5.5 |
| Pulls the hinge back, up, or down | 40, 40 or 60 N | 2.6, 4.2, 4.6 |
| Lifts everything by the battery case: box, case | 20 N of weight | 3.0, 2.6 |
| Pulls the pack without pressing its button: case at the latch and tabs, pack cover, pack tabs, catch | 20 N | 3.8, 2.4, 2.6, 2.4, 2.3 (rough) |
| Presses the pack's button far enough to let go | 3.2 N | 3.0 |

This is an estimate and not a test of a printed box. A badly printed part can break at about 70% of these loads, so carry the box by its own sides.

**What to improve**

- A clock with dose times, set from a phone, so that three doses a day work well. The receiver could send the time.
- One contact for each compartment, for a weekly organizer, so that the right dose is checked and not only the lid.
- A lid that clicks shut, a child-resistant version that older hands can still open, and plastic approved for contact with medicines.
- One board with its own certified radio module, the charger and a Hall switch, that wakes on the lid in place of looking twice a second.
- A warning at the receiver when the box falls silent.
- A battery and charger with a temperature sensor, and a USB-C socket that works with every cable.
- A different key in each unit, set at the factory, and encryption on the home link too.

**What to look at for approval** (a starting point, not legal advice, so ask a test laboratory)

| For | Look at |
|---|---|
| Whether it counts as a medical device | India's Medical Devices Rules, 2017, and the EU's Regulation 2017/745. This depends on what you promise, so settle it first |
| Child-resistant packs | ISO 8317:2015. This design does not claim to meet it |
| Health data | India's Digital Personal Data Protection Act, 2023, and the GDPR in Europe |
| Radio in India | Equipment Type Approval (ETA) from the WPC wing |
| Battery in India | BIS registration, IS 16046, which follows IEC 62133 |
| Sending batteries | UN 38.3 |
| Europe | CE marking under the Radio Equipment Directive, with EN 300 220 for this kind of radio |

## In this repository

| Folder | What is in it |
|---|---|
| [`firmware/medicine_reminder`](firmware/medicine_reminder) | The program. `dose_timer.h` times the wait, and `contact_watch.h` watches the lid. `sensor_node.h` and `sensor_link.h` are shared with other sensor products and come from the [receiver's repository](https://github.com/boodskap/lora-receiver) |
| [`lorawan`](lorawan) | Payload formatter for The Things Stack and ChirpStack |
| [`hardware`](hardware) | STL, 3MF and STEP files, and the source of the 3D model in `source` |
| [`hardware/pcb`](hardware/pcb) | The circuit board: KiCad 9 files, files for the board maker, and `board.py`, which it was made from |
| [`docs`](docs) | Wiring diagram and pictures |
| [`tests`](tests) | Checks that need no hardware: `tests/run.sh` |
| [`packaging`](packaging) | Cardboard box and thermocol insert: cutting files, paper patterns and the packing guide |

## License

[MIT](LICENSE). The program uses [RadioLib](https://github.com/jgromes/RadioLib), which has the MIT license too.
