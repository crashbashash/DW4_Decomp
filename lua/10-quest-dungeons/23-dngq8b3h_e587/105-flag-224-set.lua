-- gbox16.lua
-- Runs when box group 16 is finished and sets flag 224. start.lua puts this group (GBOX-H16) out only while the flag
-- is off, so this box does not stand there again when the party comes back to the stage.
be:FLGset(224, 1)
