-- gbox03.lua
-- Runs when box group 3 of this stage is finished. Sets flag 162 (box group 3 finished), so that start.lua does not
-- put this box up again the next time the stage is loaded.
be:FLGset(162, 1)
