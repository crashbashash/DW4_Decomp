-- veryhard.lua
-- Turns on flag 70 (Final boss (Devimon) defeated) with flags 406, 407 and 501 to 507, turns off flag 508 (the first
-- death still brings an explanation), then shows one message; the developers named it 'veryhard'.
be:FLGset(70, 1)
be:FLGset(406, 1)
be:FLGset(407, 1)
be:FLGset(501, 1)
be:FLGset(502, 1)
be:FLGset(503, 1)
be:FLGset(504, 1)
be:FLGset(505, 1)
be:FLGset(506, 1)
be:FLGset(507, 1)
be:FLGset(508, 0)
mswk80102 = "TALKFONT02/font00/I<310>"
funcOneMessage(mswk80102)
funcCloseMessage("talk", "n_digilfm", "デジルフ")
be:DMrun()
