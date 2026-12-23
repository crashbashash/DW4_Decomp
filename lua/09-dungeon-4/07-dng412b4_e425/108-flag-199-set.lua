-- gbox16.lua
-- Runs when box group 16 (GBOX-16, one box with something in it) is finished. Sets flag 199, which records this: the
-- stage's start script puts this box out only while the flag is off, so it does not stand there again on the next
-- visit.
be:FLGset(199, 1)
