-- gbox08.lua
-- Runs when box group 8 is finished and sets flag 216. The stage's start puts out the group GBOX-H08 only while this
-- flag is off, so this box does not stand there again when the players come back.
be:FLGset(216, 1)
