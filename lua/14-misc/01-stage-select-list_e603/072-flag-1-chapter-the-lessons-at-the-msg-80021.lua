-- time03.lua
-- Developers' shortcut that sets the story to the chapter in which Dry Land is open (flag 4): Leomon is free (20),
-- Boss 1, Apocalymon, is defeated (67), the party gets key items 0 to 3 and loses 4 to 10. Run from the second page
-- of the time menu (b0001002) of the Digi-Elf n_digilff number 0; a message confirms it.

-- Chapter: the lessons at the beginning, over.
be:FLGset(1, 0)
-- 501-503 openings, 504 no i_breakcur, 505-507 help; 320, 322, 323, 325-327 Ophanimon/Seraphimon; 321 shop and 324
-- even console, 329-332 devices; 333 Gekomon, 335 Leomon talks; 383 lift; 328 unused.
be:FLGset(501, 1)
be:FLGset(502, 1)
be:FLGset(320, 1)
-- Chapter: Death Valley is open; over by now.
be:FLGset(2, 0)
be:FLGset(503, 1)
be:FLGset(504, 1)
be:FLGset(505, 1)
be:FLGset(506, 1)
be:FLGset(507, 1)
-- Off: the first death no longer brings an explanation (end_g_000bcaps.lua asks for it).
be:FLGset(508, 0)
-- Flag folder, key items: 0 Blosso, 1 Mammothmon, 2 Boat Key, 3 Ophanimon, 4 SkullGrey, 5 Scorpio, 6 Shogun, 7
-- MRdelta04, 8 Diaboro, 9 MRepsilon05, 10 LordKnight (IDs except 2). SET gives, CLR takes.
be:SYSctlFlagFolder("SET", 0)
be:SYSctlFlagFolder("SET", 1)
be:FLGset(383, 1)
-- Leomon is free, Goblin Fortress is done.
be:FLGset(20, 1)
be:FLGset(322, 1)
be:SYSctlFlagFolder("SET", 2)
-- Boss 1 (Apocalymon) defeated.
be:FLGset(67, 1)
-- Has no effect: the same flag is cleared again further down, so it ends off.
be:FLGset(323, 1)
-- Chapter: Death Valley's boss is beaten; replaced by flag 4 below.
be:FLGset(3, 0)
be:SYSctlFlagFolder("SET", 3)
-- These seven flags are on from this chapter on; time02 still leaves them off.
be:FLGset(321, 1)
be:FLGset(329, 1)
be:FLGset(330, 1)
be:FLGset(331, 1)
be:FLGset(332, 1)
be:FLGset(324, 1)
be:FLGset(325, 1)
-- Chapter: Dry Land is open.
be:FLGset(4, 1)
-- From here on everything that comes later in the story is cleared.
be:SYSctlFlagFolder("CLR", 4)
be:SYSctlFlagFolder("CLR", 5)
-- 50: scorpion gates of stag0204 open; 82: talk with Seraphimon held; 56: lever in stag0301 hit; 57: console in
-- stag0302 used; 904: never asked for. 50, 82 come on in time04, the others in time05.
be:FLGset(50, 0)
-- Boss 2 (BelialVamdemon) defeated.
be:FLGset(68, 0)
be:FLGset(323, 0)
be:FLGset(82, 0)
be:FLGset(335, 0)
be:FLGset(326, 0)
-- Chapter: Venom Jungle is open.
be:FLGset(5, 0)
be:FLGset(56, 0)
be:FLGset(57, 0)
be:SYSctlFlagFolder("CLR", 6)
be:SYSctlFlagFolder("CLR", 7)
be:SYSctlFlagFolder("CLR", 8)
be:FLGset(333, 0)
be:FLGset(904, 0)
-- Boss 3 (Lucemon) defeated; flag 6 below is the chapter in which Machine Pit is open.
be:FLGset(69, 0)
be:FLGset(327, 0)
be:FLGset(6, 0)
-- Dungeon 4 (LordKnightmon) cleared.
be:FLGset(83, 0)
be:SYSctlFlagFolder("CLR", 9)
be:SYSctlFlagFolder("CLR", 10)
be:FLGset(328, 0)
-- Final boss (Devimon) defeated; flag 86 below: main story cleared.
be:FLGset(70, 0)
be:FLGset(86, 0)
mswk80021 = "TALKFONT02/font00/I<204>"
funcOneMessage(mswk80021)
funcCloseMessage("talk", "n_digilff", "デジルフ")
be:DMrun()
