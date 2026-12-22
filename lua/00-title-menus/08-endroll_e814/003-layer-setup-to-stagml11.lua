-- first.lua
-- Plays the staff credits when the stage begins: stops the old music, starts the staff roll music once it is ready,
-- and shows the rolling credits over their background. When the roll has closed, the game goes to stage stagML11 at
-- entrance 0.
be:DMsetSD("SOUND", nil, -1, "BGMSTOP")
be:DMsetSD("SOUND", nil, -1, "ENVSTOP")
be:DMsetSD("SOUND", nil, -1, "PLAYatPAUSE", "STAFFROL")
be:DMchkSD("SOUND", nil, -1, "ISALLREADY", "!=1")
be:DMsetSD("SOUND", nil, -1, "PAUSEOFF", "STAFFROL")
be:DMsetSD("MODELCTRL", "j_endback", 0, "GENERATE", "SQ_OPEN")
be:DMsetSD("MODELCTRL", "j_endroll", 0, "GENERATE", "SQ_OPEN")
be:DMsetSD("MODELCTRL", "j_endback", 0, "SQ_GOTOEVO", 4000)
be:DMsetSD("MODELCTRL", "j_endback", 0, "SQ_GOTOCLO", 8000)
be:DMchkSD("MODELCTRL", "j_endroll", 0, "ISSEQNAME", "SQ_CLOSE", "==0")
be:DMchkSD("MODELCTRL", "j_endroll", 0, "ISRUN", "!=0")
be:DMsetSD("PLAYERPOINT", nil, -1, "SETGENERATEPOS", "I<0>", 10)
be:DMsetSD("STAGECTL", nil, -1, "NEXTSTAGE", "stagML11", 10)
be:DMrun()
funcFirstLayerSet()
