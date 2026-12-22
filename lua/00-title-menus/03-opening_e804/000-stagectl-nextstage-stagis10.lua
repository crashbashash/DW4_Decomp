-- nextStage.lua
-- Leaves the opening movie: sends the game on to the stage stagis10 one frame later. No other script of this stage
-- calls it by name.
be:sd("STAGECTL", nil, -1, "NEXTSTAGE", "stagis10", 1)
