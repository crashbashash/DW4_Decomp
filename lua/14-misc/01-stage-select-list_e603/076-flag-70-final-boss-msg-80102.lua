-- veryhard.lua
-- Developers' shortcut to the state 'very hard': marks the final boss Devimon as beaten (flag 70), turns on flags
-- 406, 407 and 501 to 507, and a message confirms the change. It does not set the difficulty itself; how these flags
-- bear on it is not shown in this stage. Run by the last of the three choices in the talk with the Digi-Elf n_digilfm
-- number 2.

-- 70: the final boss (Devimon) is beaten. No script of this stage asks for it.
be:FLGset(70, 1)
-- The script hard turns 406 on too, but 407 (next line) off. What 406 and 407 stand for is not known; no script of
-- this stage asks for them.
be:FLGset(406, 1)
be:FLGset(407, 1)
-- 501 to 503: opening scenes of the quest lobby, Main Lobby and practice stage shown; 504: signs i_breakcur hidden;
-- 505, 506: valley, 507: Security Hole explained. hard turns them all on too.
be:FLGset(501, 1)
be:FLGset(502, 1)
be:FLGset(503, 1)
be:FLGset(504, 1)
be:FLGset(505, 1)
be:FLGset(506, 1)
be:FLGset(507, 1)
-- 508: the first death still brings an explanation. Off, so the game-over scene (end_g_000bcaps) leaves it out.
be:FLGset(508, 0)
mswk80102 = "TALKFONT02/font00/I<310>"
funcOneMessage(mswk80102)
funcCloseMessage("talk", "n_digilfm", "デジルフ")
be:DMrun()
