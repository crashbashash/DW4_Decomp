-- gbox07.lua
-- Runs when box group 7 is finished and sets flag 215. The stage's start puts out the group GBOX-H07 only while this
-- flag is off, so this box does not stand there again when the players come back.
be:FLGset(215, 1)
