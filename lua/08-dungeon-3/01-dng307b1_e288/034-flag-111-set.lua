-- gbox03.lua
-- Runs when box group 3, a single box, is finished. Sets flag 111, which start.lua asks for: while it is off, the
-- group is set up each time the stage is entered, so once it is on this box does not come back.
be:FLGset(111, 1)
