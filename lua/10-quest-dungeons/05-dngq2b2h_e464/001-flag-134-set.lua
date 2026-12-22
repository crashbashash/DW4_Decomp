-- gbox01.lua
-- Runs when box group GBOX-01 is finished: sets flag 134. The stage's start script starts the box groups GBOX-H01 and
-- GBOX-V01 only while this flag is off.
be:FLGset(134, 1)
