# Register Windows Simulator

each register window possesses three different register groups:
- in = parameter registers
- loc = local registers
- out = temporary registers

level j     | in (I) | loc (L) | out (I) |
level j+1                      | in  (I) | loc (L) | out (I) |

each register window shares its temporary registers with the register windows of the procedure it calls

every register window has I + L cells
with N windows, N * (I + L)