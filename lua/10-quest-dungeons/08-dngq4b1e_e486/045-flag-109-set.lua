-- gbox02.lua
-- Runs when box group 2 is finished. Sets flag 109, which start.lua asks for: it puts the group's one box (GBOX-E02)
-- out only while the flag is off, so this box does not stand there again when the stage is next entered.
be:FLGset(109, 1)
