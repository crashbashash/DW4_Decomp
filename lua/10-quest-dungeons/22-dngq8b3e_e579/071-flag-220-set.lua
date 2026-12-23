-- gbox12.lua
-- Runs when box group 12 is finished and sets flag 220 (box group 12 done). The stage's start puts this box there
-- only while the flag is off, so it does not come again when the party returns.
be:FLGset(220, 1)
