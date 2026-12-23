-- gbox02.lua
-- Runs when box group 2 (GBOX-02, one box with something in it) is finished. Sets flag 128, so that start.lua does
-- not put this box up again when the stage is next entered.
be:FLGset(128, 1)
