-- gbox04.lua
-- Runs when box group 4 of this stage is finished. Sets flag 163 (box group 4 finished), so that start.lua does not
-- put this box up again the next time the stage is loaded.
be:FLGset(163, 1)
