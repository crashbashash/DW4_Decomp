-- gbox16.lua
-- Runs when box group 16 is finished and sets flag 224 (box group 16 done). The stage's start puts this box there
-- only while the flag is off, so it does not come again when the party returns.
be:FLGset(224, 1)
