-- matf05.lua
-- Shows the name of the Appraisal Keeper's place in the lobby to whichever player steps on it, with one text for each
-- of players 1 to 4 and a fifth for somebody playing alone. Runs when a player enters or leaves the area.

-- The same name for players 1 to 4, each in a line of his own (font00 to font03).
mswk66009 = "POINTFONT00/font00/I<142>"
mswk66025 = "POINTFONT00/font01/I<142>"
mswk66041 = "POINTFONT00/font02/I<142>"
mswk66057 = "POINTFONT00/font03/I<142>"
-- For somebody playing alone: the same name, but on one line instead of two. Why it differs is not known.
mswk66073 = "POINTFONT00/font04/I<143>"
-- First a place, then a direction in degrees; what exactly is put there is decided by PintmessOpen in boot.lua.
PintmessOpen("V<-220,55,240>/V<0,135,0>", mswk66009, mswk66025, mswk66041, mswk66057, mswk66073)
