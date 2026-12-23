-- gbox09.lua
-- Runs when box group 9 is finished and sets flag 217. start.lua puts this group (GBOX-H09) out only while the flag
-- is off, so this box does not stand there again when the party comes back to the stage.
be:FLGset(217, 1)
