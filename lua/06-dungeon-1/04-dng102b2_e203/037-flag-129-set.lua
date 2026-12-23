-- gbox03.lua
-- Runs when box group 3 (GBOX-03, one box with something in it) is finished. Sets flag 129, so that start.lua does
-- not put this box up again when the stage is next entered.
be:FLGset(129, 1)
