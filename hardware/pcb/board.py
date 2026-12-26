"""Cattle collar board for its own case. x and y are the case's own (as in base.part.txt)."""
from boardkit import Board, run
b = Board("cattle_collar", "Cattle collar board", date="2026-12-26",
          outline=[(7.7, -13.9, .6), (44.5, -13.9, .6), (44.5, 17.4, .6), (7.7, 17.4, .6)],
          holes=[(11.1, -10.5, 2.2), (41.1, -10.5, 2.2)],
          texts=[("CATTLE COLLAR", 32.6, -11.4, {"size": 0.8})],
          notes=["No sensor on this board: the accelerometer is inside the XIAO nRF52840 Sense. It must be the Sense version.",
                 "Pins as in cattle_collar.ino: D0, D6 and D7 stay free."])
b.core(xiao=(16.8, 6.0), wio=(35.4, 6.0), rot=0, d0=None, d6=None, d7=None)
b.battery(plug=(20.7, -10.1), plug_rot=180, fet=(35.4, 5.5), fet_rot=90, res=(31.7, 5.5), res_rot=90)
b.radio_caps(c10u=(31.7, 12.0), c100n=(35.4, 12.0))
run(b)
