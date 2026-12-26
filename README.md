# Cattle Activity Collar

A battery unit on a neck strap that tells you how active a cow or buffalo was in the last hour, and warns you when it has not moved at all for a long time. For dairy farms, herds and gaushalas. It reports to a [home receiver](https://github.com/boodskap/lora-receiver) or a LoRaWAN gateway. You can print and build it yourself.

![Cutaway of the unit hanging under a cow's neck](docs/images/cutaway.png)

![Top and bottom of the circuit board](docs/images/pcb.png)

![The board with the radio boards on it](docs/images/pcb_assembled.png)

> [!IMPORTANT]
> **It does not detect illness, heat or calving, and it replaces neither a vet nor a daily look at the herd.** It only says how much the neck moved. No news does not mean that an animal is well.

> [!NOTE]
> This is an open-source prototype, shared for you to build, learn from and improve. The programs are tested on a computer, and trying them on real boards is the next step. Please review the design for your own needs and use it at your own discretion. If you build one, we'd love to hear how it goes.
>
> All its limits are guesses so far. Ask a vet before you put it on an animal.

## What it does

- **Shows activity.** The share of the last hour in which the animal was clearly moving, every 15 minutes.
- **Warns when it is too still.** If the neck has not moved at all for 3 hours, the receiver warns you, so that somebody goes and looks. You can change the time.
- **Lets go when it is caught.** A weak link in the strap is meant to break when the collar hooks on a branch or a rail. [Test it](#the-collar-and-its-weak-link) before you rely on it.
- **No sharp parts.** Everything outside is rounded, and the screw heads lie deep in the plastic.
- **Runs 10 to 12 months on a charge.** That is [worked out, not measured](#battery-life). It charges with any USB-C cable.
- **Home receiver or LoRaWAN.** Each collar can use either, and you can switch it later without opening it. Both can pass the readings on to [Boodskap](https://boodskap.io), an IoT platform.

```mermaid
flowchart LR
  A[Cattle collar] -- LoRa --> R[Home receiver]
  B[Cattle collar] -- LoRaWAN --> G[Gateway and network server]
  R --> D[Warning on display and web page]
  R -- home Wi-Fi --> S[Boodskap]
  G --> S
```

There is no solar panel. A panel on a collar gets dirty, licked and rubbed, so a larger battery does the job.

**What it must not be used for:** calves and small animals, people, finding a lost animal (it has no position), or as the only watch over a sick or calving animal.

## Contents

[Parts and cost](#parts-and-cost) · [Printing](#printing) · [Wiring](#wiring) · [Circuit board](#circuit-board) · [Loading the firmware](#loading-the-firmware) · [Assembly](#assembly) · [The collar and its weak link](#the-collar-and-its-weak-link) · [Putting it on](#putting-it-on) · [Using it](#using-it) · [How it decides](#how-it-decides) · [Battery life](#battery-life) · [LoRaWAN](#using-a-lorawan-gateway) · [Strength](#strength) · [Limits and cautions](#limits-and-cautions) · [Packaging](#packaging) · [To make this a product](#to-make-this-a-product)

## How it fits together

The picture at the top shows it from the side, cut open: the unit hangs under the neck by its own weight, with the shell toward the ground.

![Exploded view of the unit with every part named](docs/images/exploded.png)

The strap runs straight between the base and the clamp, so the pull of the collar goes through the strap and not through the plastic. The pictures are drawn from the 3D model. Small details on the bought boards are simplified, and the antenna, the wires, the buckle and the weak link are left out. The pictures show the unit with its [circuit board](#circuit-board). It can also be [wired by hand](#wiring), in the same case.

The unit is 112 × 60 × 42 mm and weighs about 275 g, calculated. With the strap, buckle and rings the collar is about 0.5 kg.

## Parts and cost

One collar costs about **₹2,500** in electronics, plus about ₹700 for the case and the strap, before delivery. The circuit board and its small parts come on top. The [receiver](https://github.com/boodskap/lora-receiver#parts-and-cost) costs about ₹3,100 and serves up to 64 sensors. Prices were seen in December 2026, and those marked "est." are estimates.

| Part | Qty | About ₹ |
|---|---|---|
| **Electronics** | | **2,500** |
| Seeed XIAO nRF52840 **Sense** ([DigiKey India](https://www.digikey.in/en/products/detail/seeed-technology-co-ltd/102010469/16652896)) | 1 | 1,490 |
| Seeed Wio-SX1262 for XIAO, LoRa radio ([Evelta](https://evelta.com/wio-sx1262-lora-module-for-xiao-seeed-studio)) | 1 | 617 |
| LiPo cell 103450, 3.7 V 1800 mAh, with protection board, at most 50.5 mm long over everything ([Probots](https://probots.co.in/3-7v-1800mah-lipo-battery-103450-open-ended.html)) | 1 | 339 |
| JST plug and socket with wires, 2-pin ([Probots](https://probots.co.in/jst-sm-2-pin-connector-pair-15cm-wire.html)) | 1 | 39 |
| **Case and collar** | | **700 (est.)** |
| ASA filament, about 210 g, and TPU filament, about 6 g | | 350 |
| M3 × 30 mm pan head screws, stainless, self-tapping for plastic | 6 | 30 |
| Nylon webbing, 40 mm wide and 2.4 mm thick, 1.6 m | 1 | 60 |
| Steel roller buckle for 40 mm webbing | 1 | 40 |
| Welded steel D-ring, 40 mm | 2 | 40 |
| Nylon cable ties, 4.8 mm wide, rated 22 kg (50 lb) | 1, and spares | 10 |
| Flat flexible 865 MHz antenna, soft foam, double-sided tape, heat-shrink | | 170 |

> **The battery cell's length:** ask the shop for it or measure it before you buy several: many are 51 to 54 mm and do not fit. Never press, bend or fold a cell to make it fit. If yours is longer, take type 103048 (48 x 30 x 10 mm, about 1500 mAh) or 103040 (40 x 30 x 10 mm, 1200 mAh), also with a protection board. The battery then lasts about a sixth or a third less. Fill the space that is left with soft foam, so that the cell cannot slide.

- **It must be the Sense version.** The plain XIAO nRF52840 has no accelerometer.
- The pages of the two radio boards could not be opened again for this product. Their prices are from other products of this family, seen this month. Check the stock.
- We found no Indian price for 40 mm webbing, buckles and rings by the piece. A saddle maker or a bag maker has them, and can sew them too.
- For the circuit board: the [parts list](hardware/pcb/fabrication/cattle_collar_parts_list.csv), a lead with a JST PH 2-pin plug for the battery in place of the plug above, and two M2 × 5 mm screws. The price depends on the maker.

You also need a soldering iron, a meter, a luggage scale, a USB-C cable and a USB charger.

## Printing

The STL files in [`hardware/stl`](hardware/stl) are already turned the right way up, and none needs supports. The two 3MF files hold whole plates, one for each material. [The STEP file](hardware/cattle_collar.step) and [the parametric source](hardware/source) are there for changes.

| File | Copies | Material |
|---|---|---|
| `shell`, `base`, `strap_clamp` | 1 each | ASA, because of the sun |
| `seal_TPU`, `usb_plug_TPU` | 1 each | TPU 95A |

- Use a 0.4 mm nozzle, 0.2 mm layers, **6 walls and 100% infill.** Use well dried filament and an enclosed printer. The strength depends on how well the layers stick, so do not save here.
- **The clamp stands on its end.** Flat on the bed it would hold only about half as much. Give it a brim of 8 mm.
- Print ASA with fresh air, because its fumes are unhealthy.
- Smooth every edge that an animal or your hand can touch. Throw away a part with a crack or loose layers.
- PLA softens in the sun. Do not use it.

## Wiring

This is the way to build it by hand. The [circuit board](#circuit-board) below replaces it.

The diagram is also in [a PDF](docs/wiring_diagram.pdf) for printing.

![Wiring diagram with every part named](docs/images/wiring.png)

| From | To |
|---|---|
| Battery +, through the plug | XIAO BAT+ pad |
| Battery −, through the plug | XIAO BAT− pad |
| Wio-SX1262 | plugs onto the XIAO's two pin rows |
| LoRa antenna | the small round socket on the Wio-SX1262 |

The BAT pads are under the XIAO: solder that lead before the radio board covers them. D0, D6 and D7 stay free.

**Cut pin D0 before you join the two boards.** The radio board ties D0 to 3V3 through 10 kΩ and has a button on it. This sensor does not use D0, but the cut never does harm, and other sensors of this family need it.

1. Find D0: the first pin on the left, with the XIAO's USB socket at the top.
2. Cut that pin flush with its black strip, so that it cannot enter the radio board.
3. Plug the boards together. With no battery and no USB, a meter must not show about 10 kΩ between D0 and 3V3 on the XIAO.

## Circuit board

The pictures of the board are [at the top of this page](#cattle-activity-collar).

The board replaces the wiring above. The radio boards are the same bought ones, and the program does not change. It adds protection against a battery plugged in the wrong way round, and two capacitors at the radio's supply. The movement sensor is still the one inside the XIAO **Sense**.

> [!IMPORTANT]
> This board has been designed and checked on a computer only. Nobody has made or tested one. Have someone qualified review it before you order it.

**Try its shape on paper first.** Print the [paper template](hardware/pcb/fabrication/cattle_collar_paper_template.pdf) on A4 at 100 % ("Actual size"), check its rulers, stick it on card, cut it out and lay it in the printed case. It shows the outline, the screw holes and the height, not the circuit.

**Order it** with [`cattle_collar_gerbers.zip`](hardware/pcb/fabrication/cattle_collar_gerbers.zip): 2 layers, 1.6 mm thick, lead-free finish, 36.8 × 31.3 mm. The [parts list](hardware/pcb/fabrication/cattle_collar_parts_list.csv) and the [placement file](hardware/pcb/fabrication/cattle_collar_placement.csv) are for a maker who also fits the small parts. Fill in the shop's part numbers yourself, because we have not checked any. The [schematic](hardware/pcb/fabrication/cattle_collar_schematic.pdf) shows the circuit, and the folder [`hardware/pcb`](hardware/pcb) opens in KiCad 9.

It has one plug: BATTERY (JST PH, 2 pins), with + and − as marked.

1. Solder the small parts, or let the board's maker do it, and then the battery socket.
2. Solder a short stiff wire to each BAT pad under the XIAO, pointing straight down. Put the XIAO on with these wires through the two inner holes, + to +. Check that they touch nothing else, solder the 14 pins and then the two wires, and cut them short. D0 needs no cut here, because the board leaves it open.
3. Solder two 1 × 7 pin rows for the radio board. Plug it on **face down, with its button at the end marked BUTTON**. The wrong way round puts the supply on the wrong pins. Fit the antenna.
4. Cut everything that sticks out below the board to 1.5 mm or less.
5. Check with a meter that BAT+ and GND, 3V3 and GND, and 5V and GND are not joined.
6. Power it from USB only at first, without the battery, and load the program. Then unplug USB, check the battery plug's + and − with a meter, and plug it in.

Measure your radio kit before you order. The height of the radio board's sockets (8.5 mm assumed), the thickness of both boards (1.2 mm) and the length of the pins are our estimates. In the 3D model the board fits the case with these sizes. The pictures of the radio boards are simplified.

## Loading the firmware

The program loads from the Arduino IDE over USB-C. **Fit the antenna before you power the radio.**

1. In Preferences, add this board address: `https://files.seeedstudio.com/arduino/package_seeeduino_boards_index.json`
2. In Boards Manager, install **Seeed nRF52 Boards**. In Library Manager, install **RadioLib 8.0.0**.
3. Open `firmware/cattle_collar`, choose **Seeed XIAO nRF52840 Sense**, and upload. If the port does not appear, press the reset button twice quickly.

**Then give it the key of your home.** Until then it speaks with a key that is published in this repository, so anybody could pose as your sensor. On the receiver's page, open **Add a sensor** and press **Show the line**. With the sensor on USB, open the Serial Monitor, with line ending "New Line", send that line, and close the Serial Monitor again. You can do this now, before you close the case.

The green light blinks once when the radio works. Five red blinks mean that the radio was not found. The receiver needs the version from 26 December 2026 or later to know this sensor.

## Assembly

Test everything on the table first: load the program, and see that the collar appears on the receiver's web page. Finish all soldering before the battery goes into the case. With the circuit board, follow its [own steps](#circuit-board) first.

1. Lay the circuit board on the two posts and the low wall of the base, with the USB socket over the low wall, and fix it with two **M2 × 5 mm** screws. Longer ones would come through toward the strap.
   Wired by hand, the radio stack goes in the same place on thin double-sided tape instead. Pack it so that its USB socket sits level with the opening in the shell. Try a cable before you fix it.
2. Stick the battery flat on the base with foam tape, beside the board. Its wires go through the gap in the shell's inner wall, and must not be pinched. Never press, bend or pierce it.
3. Stick the antenna flat under the shell's roof, above the battery, and lead its cable through the same gap. Put a piece of soft foam, about 8 mm thick, between the antenna and the battery. The unit hangs upside down, so this foam holds the battery up. It must fill the space without pressing hard.
4. Check the battery's + and − with a meter against the plug on the board. If they are swapped, change the plug one wire at a time, so that the two never touch. Plug it in.
5. Put the seal on the base, and the shell on the seal. No wire may lie across the seal.
6. Lay the strap in the clamp's channel, with the clamp on the neck side of the base. Close everything with the six **M3 × 30 mm** screws, a little at a time and crosswise, until the seal is just pressed. Do not use force: the threads are cut in plastic. Longer screws can come through the shell.
7. Push the rubber plug into the USB opening, with its peg in the small hole beside it.
8. Put the closed unit under water for ten minutes, dry it and open it. If it is wet inside, do not use it. Do this with a unit without electronics first.

The six screws hold the strap **and** close the case. Changing the strap opens the case, so check the seal each time.

## The collar and its weak link

A strong collar that hooks on something can hurt or strangle an animal. So one place in the strap is weaker than all others: two steel rings joined by **one single nylon cable tie**.

1. Cut the webbing into a long piece (about 1.2 m) and a short one (about 0.4 m), and melt the ends.
2. Sew a D-ring to one end of the long piece, and the holes or slots for the buckle at the other. Sew the buckle to one end of the short piece, and the second D-ring to its other end. Use strong polyester thread and a sewn box with a cross, 40 mm long. A saddle maker does this well.
3. Pass the long piece through the unit, as in the assembly.
4. Join the two rings with **one** cable tie, 4.8 mm wide and rated 22 kg. Cut its end flush and turn the head outward, away from the skin.

> [!WARNING]
> **Test the weak link before any animal wears it.** Pull five ties of your packet, through the same two rings, with a luggage scale. They should all break at about 20 to 35 kg. If they hold more, use a weaker kind. Never use two ties, wire, steel ties or a knot in their place.

- **It is a compromise that nobody has tested on cattle.** We found no accepted breaking force for a cattle collar. If the unit itself is caught, both sides of the strap pull, so the animal can feel up to about twice the tie's strength.
- **Weak links are known to be unreliable.** In a [survey of wildlife researchers](https://ouci.dntb.gov.ua/works/4ERYjkNl), weak links on tracking collars worked in fewer than half of the cases reported. Sun, heat and wet change them. Use black ties made for outdoors, **replace the tie every 3 months**, and look at the collar often.
- A collar that falls off lies still, so the collar should warn after 3 hours. Pick it up at once: another animal can chew it.

## Putting it on

- **Only for grown cattle and buffalo of about 250 kg or more.** Not for calves, growing animals, goats or sheep. The collar must stay far below 1% of the animal's weight.
- Do it with somebody the animal knows, and tie it up or use a head gate. Keep your fingers out from between strap and neck.
- The unit hangs **under** the neck, with the shell away from the skin. A flat hand must fit easily between the strap and the neck, also when the animal has its head down to eat. It must not be able to slip over the ears or let a hoof in.
- **Watch the animal for the first hour,** and look again the same evening and the next day.
- **Every week,** feel under the strap and the unit for sores, wet skin, lumps and dirt, and see that it still fits. Take it off at the first sore.
- **No other animal may chew it.** Cows lick and chew what hangs on their neighbours. Throw away a unit with bite marks, a crack or a missing plug. Swallowed plastic, metal or a battery is dangerous: call a vet.
- Take it off for transport, and before an animal is sold or slaughtered.
- Do not tie, lead or lift an animal by this collar, and do not hang a bell or a rope on it. The weak link would let go.

## Using it

1. Set up the [LoRa Receiver](https://github.com/boodskap/lora-receiver) and open its web page. The collar has its own card there, where you can give it the animal's name or tag number.
2. Put the collar on after you take it off the charger. The first minute does not count.
3. After an hour the activity covers a whole hour. Watch it for a week or two to learn what is usual for this animal. Compare it with itself, not with other animals.

**When it warns, go and look at the animal.** A deep rest can cause a warning, and so can a collar that fell off.

**To charge it,** take the collar off, dry it, open the rubber plug and connect a USB-C cable. **Never charge it on an animal.** A full charge takes about a day. Charge it indoors, away from straw. While it charges it does not watch. Press the plug back in fully, or water gets in.

**A collar lying in a drawer warns too** after 3 hours. Set `still_alarm_min` to 10080 (a week) for a collar that is not in use, or leave it on the charger.

### What it reports

| Name | Meaning |
|---|---|
| `activity_percent` | the share of the last hour in which the neck was clearly moving |
| `still_min` | minutes since the neck last moved at all |
| `alarm` | yes when it has been still for `still_alarm_min` or longer. It goes back to no with the first movement |
| `sensor_fault` | sent alone when the accelerometer does not answer. Nothing is known about the animal then |
| `battery_mv`, `charging`, `battery_low` | its battery |

A change of `alarm` or `sensor_fault` is sent at once, and again until it arrives.

### Settings

They can be changed on the receiver's web page, from a LoRaWAN gateway and over USB. A change takes effect after the collar's next report.

| Name | At first | Meaning |
|---|---|---|
| `period_s` | 900 | Seconds between reports |
| `still_alarm_min` | 180 | Warn after this many minutes without any movement, 10 to 10080. The 3 hours are our guess |
| `sensitivity` | 5 | 1 to 10. With 10, gentle movements count as active too |

For USB, open the Arduino IDE's Serial Monitor with line ending "New Line" and type `help`. Close it and the collar starts again with the new settings.

## How it decides

The accelerometer measures 12.5 times a second in its low-power mode and keeps the samples in its own memory, while the processor sleeps. The program fetches them every 5 seconds and looks at how far they spread around their average.

- **Active:** the spread in 5 seconds is above a limit, 0.09 g at sensitivity 5 and 0.028 g at 10.
- **Still:** the spread stays below 0.015 g. A turn of the head should already be more.
- **Broken:** a chip that does not feel gravity is reported as a fault, and never as a still animal.

**All these limits are guesses.** No cow has worn this collar. It cannot tell eating from walking, or sleep from illness. Dairy cows usually lie 8 to 13 hours a day, in 9 to 11 rests of 60 to 100 minutes each, by published studies, and they still chew and move their heads then. That is why 3 hours without any movement seemed a fair start.

`sample_store.h` only fetches samples and knows nothing about cows, so any product with this board can use it.

## Battery life

Expect to charge it **after 10 to 12 months**. That is an estimate for a new 1800 mAh cell at the home receiver. It has not been measured.

| Per day | About mAh |
|---|---|
| Sleeping, at 20 µA (at 50 µA) | 0.5 (1.2) |
| The accelerometer, always on, taken as 25 µA: check it in the chip's data sheet | 0.6 |
| Fetching the samples every 5 seconds | 0.2 |
| 96 reports | 0.8 |
| The cell's own loss, taken as 3% a month, and its protection board | 1.8 |
| **Together** | **3.9 (4.6)** |

This counts 85% of the cell's capacity. The collar sends with more power when the receiver hears it badly, which is likely under a neck and far away. Then the battery lasts less long. The receiver shows the battery and warns when it is low.

## Using a LoRaWAN gateway

For animals on wide pasture this is the better link. You need a LoRaWAN gateway in range and a network server, such as The Things Stack or ChirpStack 4. The firmware is set to India's IN865 band. For another country, change `LORAWAN_REGION` in `config.h`, and check that your antenna and the home receiver's frequency are allowed there.

1. Connect the collar by USB and type `show` to see its DevEUI. Register it as an OTAA device, Class A, LoRaWAN 1.0.4 with regional parameters RP002-1.0.4, and then type:
   ```
   joineui 0000000000000000
   appkey  <the 32 digits from the network server>
   link lorawan
   ```
2. Paste [`lorawan/payload_formatter.js`](lorawan/payload_formatter.js) into the network server, for uplinks and downlinks.
3. Make the network server or Boodskap alert you when `alarm` or `sensor_fault` is true, **and when a collar has not been heard for some hours.**

To change settings, send a downlink on port 1. The collar takes it after its next report.

| JSON, with the formatter | Bytes | What it does |
|---|---|---|
| `{"period_minutes": 60}` | `00 01 A0 38` | Report every hour |
| `{"still_alarm_min": 360}` | `00 60 D0 05` | Warn after 6 hours without movement |
| `{"sensitivity": 7}` | `00 29 0E` | Count gentler movements as active |
| `{"link": "receiver"}` | `02` | Go back to the home receiver |

The collar keeps within 30 seconds of sending a day, which is The Things Network's fair use limit. Far from the gateway it therefore reports less often than every 15 minutes. Warnings may pass the limit.

## Strength

The printed parts were simulated on a computer in ASA with 6 walls and 100% infill. We aimed for at least twice the load. **This is not a physical test.**

| Load | Holds, in a typical print |
|---|---|
| The unit is caught and pulls away from the strap with 700 N (70 kg) at 60 °C, shell | 2.2 times |
| The same, strap clamp | 2.8 times |
| A cow leans on it, 1000 N (100 kg) on a small spot at 40 °C, shell | 2.2 times |
| Lying on it for 8 hours, 500 N (50 kg) spread out at 40 °C, shell and base | 6.5 times |

- 700 N is twice the 350 N that we allow for the strongest cable tie.
- **A badly printed part could break at 0.65 to 0.95 of the first three loads.** Pull on a finished unit with a scale and 35 kg before you use it.
- Not simulated: the screws and their threads in the plastic, kicks and falls, thousands of small loads, sun and ageing, bites, and a whole cow (300 kg and more) on one spot.

## Limits and cautions

- **Not a health monitor.** It can stay quiet over a sick animal that still moves, and it can warn about a healthy one that rests.
- **Do not depend on the warning.** A flat battery, a lost collar, water, or an animal out of range keeps it from you. The receiver says when a sensor has gone silent. Take that as a reason to go and look too.
- **Radio range.** The body and wet ground weaken the radio, and the unit hangs low. Nobody has measured the range. Walk your land with the collar before you decide on it.
- **Battery.** The cell is a lithium cell close to an animal's neck. Its case must be whole and dry. If a unit is crushed, bitten through, swollen, hot or smells, take it off the animal and lay it outdoors, away from straw. Never use an unprotected or damaged cell. Do not leave the collar in the sun off the animal, or in a hot car.
- **Water.** The seal is meant for rain, troughs and mud. It has not been tested and has no IP rating. Do not wash it with a pressure cleaner.
- **Dips and medicines** can attack ASA and TPU. Take the collar off first.
- **Your own animals only,** or with the owner's consent. Follow the animal welfare rules of your state, and ask before you use it for a study.
- **Privacy.** The readings can show when people work with the herd. Tell your workers what is measured. Readings to the home receiver are signed, so they cannot be forged without your key, but they are not encrypted. LoRaWAN encrypts them.
- **Radio rules.** The home link uses 865.4 MHz, in India's licence-exempt 865 to 868 MHz band. Other countries have other rules.

## Packaging

![The open box from above, with the collar unit and its strap in their thermocol pockets](docs/images/packaging_open.png)

A snug cardboard box, 235 x 170 x 90 mm inside, with pockets cut from flat thermocol (EPS) sheets. [`packaging`](packaging) has the cutting files, full-size paper patterns and a packing guide, with notes on sending the battery. It is a design: nothing has been cut or drop-tested yet.

## To make this a product

**Untested so far:** the print, the seal, the wiring, the circuit board, the weak link, the radio range under a neck, the battery life, and above all what real cows do.

- **Record real cows first,** with a vet and an approved plan: eating, chewing, lying, walking, sleeping, over days and with several breeds and buffaloes. Set the limits from those recordings, and count false and missed warnings.
- **A tested release** in place of the cable tie, with a known force that does not change in sun and rain.
- **Wear trials** for weeks with daily looks at the skin, on few animals first.
- **A moulded, welded case** that a cow cannot open, tested for water (IP67 or better), kicks, bites and crushing. Then the strap should not share its screws with the seal.
- **Contact charging or a battery for several years,** so that no plug can let water in.
- **One circuit board with its own certified radio module,** the accelerometer and the charger, in place of the two bought boards on [ours](#circuit-board). That would make the unit lighter and flatter.
- **More answers,** such as eating time, chewing or signs of heat, only after a proper study. Claims about health may need approval.
- **Its own secret key for each unit,** in place of the one in `config.h`.
- **Approvals to look at in India:** WPC equipment type approval for the radio, and BIS certification for the lithium cell (IS 16046). Transport tests for lithium cells (UN 38.3) apply too. Ask an animal welfare body about collars. Other countries have their own rules, such as CE and FCC. Check the current ones with a test laboratory.

## In this repository

| Folder | What is in it |
|---|---|
| [`firmware/cattle_collar`](firmware/cattle_collar) | The program. `cattle_collar.ino` and `herd_watch.h` are about cows, `sample_store.h` and `motion_chip.h` read the accelerometer. `sensor_node.h` and `sensor_link.h` are shared with other sensor products and come from the [receiver's repository](https://github.com/boodskap/lora-receiver) |
| [`lorawan`](lorawan) | Payload formatter for The Things Stack and ChirpStack |
| [`hardware`](hardware) | STL, 3MF and STEP files, and the parametric source. [`hardware/pcb`](hardware/pcb) is the circuit board: KiCad project, files to order it, and `board.py`, which made it |
| [`docs`](docs) | Wiring diagram and pictures |
| [`tests`](tests) | Checks that need no hardware: `tests/run.sh` |
| [`packaging`](packaging) | Cardboard box and thermocol insert: cutting files, paper patterns and the packing guide |

## License

[MIT](LICENSE). The program uses [RadioLib](https://github.com/jgromes/RadioLib), which has the MIT license too.
