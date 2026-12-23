-- gbox06.lua
-- Runs when box group 6 of this stage is finished. Sets flag 150 (box group 6 finished); start.lua puts this box up
-- only while it is off, so it does not come again when the stage is next entered.
be:FLGset(150, 1)
