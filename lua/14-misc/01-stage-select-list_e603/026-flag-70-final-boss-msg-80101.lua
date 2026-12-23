-- hard.lua
-- Developers' shortcut to hard mode, run by the second of the three choices in the talk with the Digi-Elf n_digilfm
-- number 2. It sets flag 70 (final boss Devimon defeated) and a fixed set of other flags, then a message says that
-- the game changes to hard mode. It does not set the difficulty itself: no script of the game calls SYSsetDifficulty,
-- and where it is set is not shown here.

-- 70: the final boss (Devimon) is beaten. No script of this stage asks for it.
be:FLGset(70, 1)
-- What 406 and 407 stand for is not known. The script veryhard turns both on, this one only 406. No script of this
-- stage asks for them.
be:FLGset(406, 1)
be:FLGset(407, 0)
-- Seen: 501-503 opening scenes (quest lobby, Main Lobby, practice), 505, 506 valley help, 507 Security Hole help; 504
-- hides signs i_breakcur. time00 clears all, time02-06 set them; not asked for here.
be:FLGset(501, 1)
be:FLGset(502, 1)
be:FLGset(503, 1)
be:FLGset(504, 1)
be:FLGset(505, 1)
be:FLGset(506, 1)
be:FLGset(507, 1)
-- The first death no longer brings an explanation; end_g_000bcaps asks for this flag.
be:FLGset(508, 0)
-- What flag 77 stands for is not known; no script of this stage asks for it.
be:FLGset(77, 0)
-- Already cleared above; the second time changes nothing.
be:FLGset(407, 0)
mswk80101 = "TALKFONT02/font00/I<45>"
funcOneMessage(mswk80101)
funcCloseMessage("talk", "n_digilfm", "デジルフ")
be:DMrun()
