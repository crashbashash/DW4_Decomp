-- gene02.lua
-- Sets flag 101 when enemy group 2 is finished, so that the area script that starts this group does not start it
-- again.
be:FLGset(101, 1)
