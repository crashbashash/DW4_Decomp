-- epic.lua
-- Clears the story flags 598 to 610, among them the finished scenes of bosses 1 to 3, dungeon 4 and the final boss.
-- After that first.lua starts the usual enemy group 30 in this stage again, not group e00, which needs all 13 flags.
-- Who calls it, why the flags are cleared and what the name epic stands for are not known.

-- 598, 599, 601, 602, 604 to 606 and 608 are story flags too; what each one stands for is not known.
be:FLGset(598, 0)
be:FLGset(599, 0)
-- 600, 603 and 607: the story scenes of bosses 1, 2 and 3 are done.
be:FLGset(600, 0)
be:FLGset(601, 0)
be:FLGset(602, 0)
be:FLGset(603, 0)
be:FLGset(604, 0)
be:FLGset(605, 0)
be:FLGset(606, 0)
be:FLGset(607, 0)
be:FLGset(608, 0)
-- 609: the story scene of dungeon 4 is done; 610: that of the final boss.
be:FLGset(609, 0)
be:FLGset(610, 0)
