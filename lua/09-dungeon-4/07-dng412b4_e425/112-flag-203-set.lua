-- gbox20.lua
-- Runs when box group 20 (GBOX-20, one box with something in it) is finished. Sets flag 203, which records this: the
-- stage's start script puts this box out only while the flag is off, so it does not stand there again on the next
-- visit.
be:FLGset(203, 1)
