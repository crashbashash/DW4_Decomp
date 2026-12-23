-- time04.lua
-- Developers' shortcut: puts the story at the chapter in which Venom Jungle is open (flag 5), with bosses 1 and 2
-- (Apocalymon, BelialVamdemon) beaten and all later progress undone. It also gives key items 0 to 5, takes 6 to 10
-- away and gives an armor, then a message confirms the change. Run from the second menu page (b0001002) of the
-- Digi-Elf n_digilff number 0.

-- Flags 1 to 6 are the chapters; only the current one is on, so those already passed are turned off here and below.
be:FLGset(1, 0)
-- 501 to 503: the opening scenes of the quest lobby, the Main Lobby and the practice stage were shown; 504: signs
-- i_breakcur hidden; 505, 506: valley explained; 507: Security Hole explained.
be:FLGset(501, 1)
be:FLGset(502, 1)
-- 320: a scene with Ophanimon and Seraphimon; no script of this stage asks for it.
be:FLGset(320, 1)
be:FLGset(2, 0)
be:FLGset(503, 1)
be:FLGset(504, 1)
be:FLGset(505, 1)
be:FLGset(506, 1)
be:FLGset(507, 1)
-- 508: the first death still brings an explanation. Off, so the game-over scene (end_g_000bcaps) leaves it out.
be:FLGset(508, 0)
-- Key items of the party: 0 Blosso, 1 Mammothmon, 2 Boat Key, 3 Ophanimon, 4 SkullGrey, 5 Scorpio, 6 Shogun, 7
-- MRdelta04, 8 Diaboro, 9 MRepsilon05, 10 LordKnight (IDs except 2). SET gives, CLR takes.
be:SYSctlFlagFolder("SET", 0)
be:SYSctlFlagFolder("SET", 1)
-- 322, 323, 325-327: Ophanimon/Seraphimon scenes; 329-332: devices g_evenconsz05; 333: Gekomon talk; 383: fortress
-- lift; 321: shop console; 324: passage 1 open; 335: Leomon talk; 328: never asked for.
be:FLGset(383, 1)
-- 20: Leomon is free, Goblin Fortress is done.
be:FLGset(20, 1)
be:FLGset(322, 1)
be:SYSctlFlagFolder("SET", 2)
-- 67: boss 1 (Apocalymon) is beaten.
be:FLGset(67, 1)
be:FLGset(323, 1)
-- 3: the chapter after Death Valley's boss, over; 4 below, the chapter in which Dry Land is open, is over too.
be:FLGset(3, 0)
be:SYSctlFlagFolder("SET", 3)
be:FLGset(321, 1)
be:FLGset(329, 1)
be:FLGset(330, 1)
be:FLGset(331, 1)
be:FLGset(332, 1)
be:FLGset(324, 1)
be:FLGset(325, 1)
be:FLGset(4, 0)
be:SYSctlFlagFolder("SET", 4)
be:SYSctlFlagFolder("SET", 5)
-- 50: the scorpion gates of stag0204 are open; 82 (below): set in the talk with Seraphimon, asked for by Leomon. No
-- script of this stage asks for them. They are on from this chapter on.
be:FLGset(50, 1)
-- 68: boss 2 (BelialVamdemon) is beaten.
be:FLGset(68, 1)
-- Already set above; the second time changes nothing.
be:FLGset(323, 1)
be:FLGset(82, 1)
be:FLGset(335, 1)
be:FLGset(326, 1)
-- The chapter chosen here: Venom Jungle is open.
be:FLGset(5, 1)
-- From here on everything later in the story is undone. 56: lever in stag0301 hit; 57: console in stag0302 used,
-- breakable door open; 333: talk with the Gekomon; 904: asked for by no stage script.
be:FLGset(56, 0)
be:FLGset(57, 0)
be:SYSctlFlagFolder("CLR", 6)
be:SYSctlFlagFolder("CLR", 7)
be:SYSctlFlagFolder("CLR", 8)
be:FLGset(333, 0)
be:FLGset(904, 0)
-- 69: boss 3 (Lucemon) is not beaten; below, 6 is the chapter in which Machine Pit is open.
be:FLGset(69, 0)
be:FLGset(327, 0)
be:FLGset(6, 0)
-- 83: dungeon 4 (LordKnightmon) is not cleared.
be:FLGset(83, 0)
be:SYSctlFlagFolder("CLR", 9)
be:SYSctlFlagFolder("CLR", 10)
be:FLGset(328, 0)
-- 70 and 86: the final boss (Devimon) is not beaten, the main story not finished.
be:FLGset(70, 0)
be:FLGset(86, 0)
-- Row 42 of the database table armor2 is the Filter Board, given to all four places without asking who plays. Why it
-- is given is not known.
be:SYSctlDeviceFolder("SET", 0, "armor2", 42, 0, 0)
be:SYSctlDeviceFolder("SET", 1, "armor2", 42, 0, 0)
be:SYSctlDeviceFolder("SET", 2, "armor2", 42, 0, 0)
be:SYSctlDeviceFolder("SET", 3, "armor2", 42, 0, 0)
mswk80022 = "TALKFONT02/font00/I<205>"
funcOneMessage(mswk80022)
funcCloseMessage("talk", "n_digilff", "デジルフ")
be:DMrun()
