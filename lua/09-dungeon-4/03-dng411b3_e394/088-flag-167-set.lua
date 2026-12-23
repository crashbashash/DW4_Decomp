-- gbox11.lua
-- Runs when box group 11 is finished and sets flag 167 (box group 11 opened). start.lua puts this box into the stage
-- only while the flag is off, so it does not stand there again on a later visit. Where it stands and what is in it is
-- not known from the scripts.
be:FLGset(167, 1)
