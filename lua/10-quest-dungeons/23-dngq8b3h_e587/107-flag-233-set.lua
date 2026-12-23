-- gbox25.lua
-- Runs when box group 25 is finished and sets flag 233. start.lua puts this group (GBOX-H25) out only while the flag
-- is off, so this box does not stand there again when the party comes back to the stage.
be:FLGset(233, 1)
