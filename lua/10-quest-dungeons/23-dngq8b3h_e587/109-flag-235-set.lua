-- gbox27.lua
-- Runs when box group 27 (GBOX-H27) is finished and sets flag 235. The stage's start puts out this group only while
-- the flag is off, so this box does not stand there again when the party comes back.
be:FLGset(235, 1)
