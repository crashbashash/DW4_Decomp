-- gbox13.lua
-- Runs when box group 13 is finished and sets flag 221 (box group 13 done). The stage's start puts this box there
-- only while the flag is off, so it does not come again when the party returns.
be:FLGset(221, 1)
