-- gbox10.lua
-- Runs when box group 10 is finished and sets flag 218. start.lua puts this group (GBOX-H10) out only while the flag
-- is off, so this box does not stand there again when the party comes back to the stage.
be:FLGset(218, 1)
