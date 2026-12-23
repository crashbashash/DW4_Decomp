-- gbox02.lua
-- Runs when box group 2 is finished, that is when its one box is broken. Sets flag 110, which start.lua asks for: it
-- puts this box out only while the flag is off, so it is not there again when the stage is next entered.
be:FLGset(110, 1)
