-- gbox12.lua
-- Runs when box group 12 is finished and sets flag 168 (box group 12 opened). start.lua puts this box into the stage
-- only while the flag is off, so it does not stand there again on a later visit. Where it stands and what is in it is
-- not known from the scripts.
be:FLGset(168, 1)
