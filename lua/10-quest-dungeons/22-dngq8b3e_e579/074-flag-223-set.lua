-- gbox15.lua
-- Runs when box group 15 is finished and sets flag 223 (box group 15 done). The stage's start puts this box there
-- only while the flag is off, so it does not come again when the party returns.
be:FLGset(223, 1)
