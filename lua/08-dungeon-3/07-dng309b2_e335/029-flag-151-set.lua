-- gbox07.lua
-- Runs when box group 7 of this stage is finished. Sets flag 151 (box group 7 finished); start.lua puts this box up
-- only while it is off, so it does not come again when the stage is next entered.
be:FLGset(151, 1)
