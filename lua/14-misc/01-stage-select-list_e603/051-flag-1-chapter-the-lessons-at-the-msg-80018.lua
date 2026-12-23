-- time00.lua
-- Developers' shortcut that puts the story back to its beginning: only the chapter of the lessons (flag 1) is on, all
-- later chapter and boss flags are off and key items 0 to 10 are taken away. Run from the first page of the time menu
-- of the Digi-Elf n_digilff number 0; a message confirms the change.

-- Chapter: the lessons at the beginning.
be:FLGset(1, 1)
-- Seen: 501-503 openings (quest lobby, Main Lobby, practice), 320 Ophanimon/Seraphimon, 505-506 valley help, 507
-- Security Hole; 504 hides signs i_breakcur. 501, 502, 320 on from time01, rest time02.
be:FLGset(501, 0)
be:FLGset(502, 0)
be:FLGset(320, 0)
-- Chapter: Death Valley is open.
be:FLGset(2, 0)
be:FLGset(503, 0)
be:FLGset(504, 0)
be:FLGset(505, 0)
be:FLGset(506, 0)
be:FLGset(507, 0)
-- On, as in a new game: the first death still brings an explanation (end_g_000bcaps.lua asks for it).
be:FLGset(508, 1)
-- Flag folder, key items: 0 Blosso, 1 Mammothmon, 2 Boat Key, 3 Ophanimon, 4 SkullGrey, 5 Scorpio, 6 Shogun, 7
-- MRdelta04, 8 Diaboro, 9 MRepsilon05, 10 LordKnight (IDs except 2). CLR takes one away.
be:SYSctlFlagFolder("CLR", 0)
be:SYSctlFlagFolder("CLR", 1)
be:FLGset(383, 0)
-- Leomon is free, Goblin Fortress is done.
be:FLGset(20, 0)
be:FLGset(322, 0)
be:SYSctlFlagFolder("CLR", 2)
-- Boss 1 (Apocalymon) defeated; flag 3 below is the chapter after it.
be:FLGset(67, 0)
be:FLGset(323, 0)
be:FLGset(3, 0)
be:SYSctlFlagFolder("CLR", 3)
be:FLGset(321, 0)
be:FLGset(329, 0)
be:FLGset(330, 0)
be:FLGset(331, 0)
be:FLGset(332, 0)
be:FLGset(324, 0)
be:FLGset(325, 0)
-- Chapter: Dry Land is open.
be:FLGset(4, 0)
be:SYSctlFlagFolder("CLR", 4)
be:SYSctlFlagFolder("CLR", 5)
-- 50: scorpion gates of stag0204 open; 82: talk with Seraphimon held; 56: lever in stag0301 hit; 57: console in
-- stag0302 used; 904: never asked for. 50, 82 come on in time04, the others in time05.
be:FLGset(50, 0)
-- Boss 2 (BelialVamdemon) defeated.
be:FLGset(68, 0)
-- Already cleared above; the second time changes nothing.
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
mswk80018 = "TALKFONT02/font00/I<201>"
funcOneMessage(mswk80018)
funcCloseMessage("talk", "n_digilff", "デジルフ")
be:DMrun()
