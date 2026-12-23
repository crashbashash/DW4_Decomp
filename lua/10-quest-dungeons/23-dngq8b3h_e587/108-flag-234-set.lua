-- gbox26.lua
-- Runs when box group 26 is finished and sets flag 234. start.lua puts this group (GBOX-H26) out only while the flag
-- is off, so this box does not stand there again when the party comes back to the stage.
be:FLGset(234, 1)
