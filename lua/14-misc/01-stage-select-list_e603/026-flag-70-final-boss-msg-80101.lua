-- hard.lua
-- Sets the story flags to a fixed state: flag 70 (final boss Devimon defeated), 406 and 501 to 507 on; 77, 407 and
-- 508 (the first death still brings an explanation) off. Then a Digi-Elf shows a message; by the developers' name
-- this is for 'hard'.
be:FLGset(70, 1)
be:FLGset(406, 1)
be:FLGset(407, 0)
be:FLGset(501, 1)
be:FLGset(502, 1)
be:FLGset(503, 1)
be:FLGset(504, 1)
be:FLGset(505, 1)
be:FLGset(506, 1)
be:FLGset(507, 1)
be:FLGset(508, 0)
be:FLGset(77, 0)
be:FLGset(407, 0)
mswk80101 = "TALKFONT02/font00/I<45>"
funcOneMessage(mswk80101)
funcCloseMessage("talk", "n_digilfm", "デジルフ")
be:DMrun()
