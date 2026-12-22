-- logo.lua
-- Plays the opening screens as a scene: shows the Bandai logo until its closing animation is over, then the rating
-- screen in the same way, and then goes on to stage stagis09.
be:DMsetSD("MODELCTRL", "j_bandailogo", 0, "GENERATE", "SQ_OPEN")
be:DMchkSD("MODELCTRL", "j_bandailogo", 0, "ISSEQNAME", "SQ_CLOSE", "==0")
be:DMchkSD("MODELCTRL", "j_bandailogo", 0, "ISSEQNAME", "SQ_CLOSE", "!=0")
be:DMsetSD("MODELCTRL", "j_rating", 0, "GENERATE", "SQ_OPEN")
be:DMchkSD("MODELCTRL", "j_rating", 0, "ISSEQNAME", "SQ_CLOSE", "==0")
be:DMchkSD("MODELCTRL", "j_rating", 0, "ISSEQNAME", "SQ_CLOSE", "!=0")
be:DMsetSD("STAGECTL", nil, -1, "NEXTSTAGE", "stagis09", 1)
be:DMrun()
