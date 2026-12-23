-- gbox09.lua
-- Runs when box group 9, a single box, is finished. Sets flag 153, which start.lua asks for: it starts this group
-- only while the flag is off, so this box does not come again when the stage is next entered.
be:FLGset(153, 1)
