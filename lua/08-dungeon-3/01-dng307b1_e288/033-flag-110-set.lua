-- gbox02.lua
-- Runs when box group 2, a single box, is finished. Sets flag 110, which start.lua asks for: while it is off, the
-- group is set up each time the stage is entered, so once it is on this box does not come back.
be:FLGset(110, 1)
