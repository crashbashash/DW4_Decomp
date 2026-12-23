-- end_g_000bcaps.lua
-- Game over: runs when a backup chip (g_000bcaps) lies there and no player is left standing, and sends the party to
-- the Main Lobby, stage stagML11. In the quests Undead Yard and Dungeon of Doom it first clears the quest's flags, so
-- that the quest is no longer under way. Otherwise the first defeat brings an explanation of backup chips and losses,
-- later ones a short message.
be:sd("ENEMY", nil, -1, "OFCTRL")
-- PLAYER2 is the group of the backup chips: they are stopped, so that this script is not called again in the next
-- frame.
be:sd("PLAYER2", nil, -1, "OFCTRL")
mswk62009 = "TALKFONT01/font00/I<0>"
-- Counter 2 remembers which dungeon or quest the party is in: 902 is Undead Yard, 906 further down is Dungeon of
-- Doom.
if be:COUNTERget(2) == 902 then
    -- The quest is given up: 377 is Undead Yard under way, 385 its middle; 409, 424 and 571 are markers for a quest
    -- in progress.
    be:FLGset(409, 0)
    be:FLGset(377, 0)
    be:FLGset(385, 0)
    be:FLGset(571, 0)
    be:FLGset(424, 0)
    be:COUNTERset(2, 0)
    -- The players' displays are hidden and the game over picture comes.
    be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/CLR")
    be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/CLR")
    be:DMsetSD("MODELCTRL", "i_fadewn01", 0, "GENERATE", "SQ_GAMEOVER")
    be:DMchkSD("MODELCTRL", "i_fadewn01", 0, "ISRUN", "==0")
    -- The music fades out in half a second and stops. QS_DONOT is made ready and starts once the message window is
    -- there.
    be:DMsetSD("SOUND", nil, -1, "VOLUMECTL2", "QS_THEME/F<1.0>/F<0.0>/F<30>")
    be:DMsetSD("SOUND", nil, -1, "BGMSTOP", "QS_THEME", 31)
    be:DMsetSD("SOUND", nil, -1, "PLAYatPAUSE", "QS_DONOT", 32)
    be:DMchkSD("SOUND", nil, -1, "ISREADY", "QS_DONOT", "!=1")
    be:DMchkSD("MODELCTRL", "i_fadewn01", 0, "ISSEQNAME", "SQ_GAMEOVER", "!=0")
    be:DMsetSD("MODELCTRL", "i_messwn", 0, "GENERATE", "SQ_OPEN")
    be:DMsetSD("TEXTCTL", nil, -1, "ALIGN", "TALKFONT01/font00/CENTER")
    g_talk = "mess"
    g_page = 0
    g_messPlayerNo = 0
    be:DMchkSD("MODELCTRL", "i_messwn", 0, "ISRUN", "==0")
    be:DMsetSD("SOUND", nil, -1, "PAUSEOFF", "QS_DONOT")
    -- One page of text: mswk61097, which is not set in this script, says that the quest Undead Yard has failed.
    funcOneMessage(mswk61097)
    be:DMsetSD("MODELCTRL", "i_messwn", 0, "SQ_CLOSE")
    be:DMchkSD("MODELCTRL", "i_messwn", 0, "ISRUN", "!=0")
    -- Off to the Main Lobby, at its usual entrance.
    be:DMsetSD("PLAYERPOINT", nil, -1, "SETGENERATEPOS", "I<0>", 1)
    be:DMsetSD("STAGECTL", nil, -1, "NEXTSTAGE", "stagML11", 1)
    be:DMrun()
elseif be:COUNTERget(2) == 906 then
    -- The same for Dungeon of Doom: 381 is this quest under way, 389 its middle.
    be:FLGset(409, 0)
    be:FLGset(381, 0)
    be:FLGset(571, 0)
    be:FLGset(424, 0)
    be:FLGset(389, 0)
    be:COUNTERset(2, 0)
    be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/CLR")
    be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/CLR")
    be:DMsetSD("MODELCTRL", "i_fadewn01", 0, "GENERATE", "SQ_GAMEOVER")
    be:DMchkSD("MODELCTRL", "i_fadewn01", 0, "ISRUN", "==0")
    be:DMsetSD("SOUND", nil, -1, "VOLUMECTL2", "QS_THEME/F<1.0>/F<0.0>/F<30>")
    be:DMsetSD("SOUND", nil, -1, "BGMSTOP", "QS_THEME", 31)
    be:DMsetSD("SOUND", nil, -1, "PLAYatPAUSE", "QS_DONOT", 32)
    be:DMchkSD("SOUND", nil, -1, "ISREADY", "QS_DONOT", "!=1")
    be:DMchkSD("MODELCTRL", "i_fadewn01", 0, "ISSEQNAME", "SQ_GAMEOVER", "!=0")
    be:DMsetSD("MODELCTRL", "i_messwn", 0, "GENERATE", "SQ_OPEN")
    be:DMsetSD("TEXTCTL", nil, -1, "ALIGN", "TALKFONT01/font00/CENTER")
    g_talk = "mess"
    g_page = 0
    g_messPlayerNo = 0
    be:DMchkSD("MODELCTRL", "i_messwn", 0, "ISRUN", "==0")
    be:DMsetSD("SOUND", nil, -1, "PAUSEOFF", "QS_DONOT")
    -- mswk61090 is not set in this script either; it says that the quest Dungeon of Doom has failed.
    funcOneMessage(mswk61090)
    be:DMsetSD("MODELCTRL", "i_messwn", 0, "SQ_CLOSE")
    be:DMchkSD("MODELCTRL", "i_messwn", 0, "ISRUN", "!=0")
    be:DMsetSD("PLAYERPOINT", nil, -1, "SETGENERATEPOS", "I<0>", 1)
    be:DMsetSD("STAGECTL", nil, -1, "NEXTSTAGE", "stagML11", 1)
    be:DMrun()
-- Not in one of the two quests, and the first defeat of all: flag 508 (the explanation is still due) is cleared, so
-- it comes only once.
elseif be:FLGisOn(508) == 1 then
    be:sd("LAYERCTL", nil, -1, "SWITCH", "WN00/CLR")
    be:FLGset(508, 0)
    -- Closes the players' status panels.
    be:DMsetSD("MODELCTRL", "i_stpnl00", -1, "SQ_CLOSE")
    be:DMsetSD("MODELCTRL", "i_stpnl01", -1, "SQ_CLOSE")
    be:DMsetSD("MODELCTRL", "i_stpnl02", -1, "SQ_CLOSEWN")
    be:DMsetSD("MODELCTRL", "i_stpnl03", -1, "SQ_CLOSEWN")
    be:DMsetSD("MODELCTRL", "i_stpnl04", -1, "SQ_CLOSEWN")
    -- First window: the party goes to the lobby and the chips stay behind, all BITS are lost, and EXP goes down but
    -- not the level.
    mswk67043 = "TALKFONT05/font00/I<1>"
    be:DMsetSD("MODELCTRL", "i_messwnsp", 0, "GENERATE", "SQ_OPEN")
    be:DMsetSD("TEXTCTL", nil, -1, "TEXTSET", mswk67043)
    be:DMchkSD("MODELCTRL", "i_messwnsp", 0, "ISRUN", "==0")
    be:DMchkSD("MODELCTRL", "i_messwnsp", 0, "ISSEQNAME", "SQ_OPEN", "==0")
    be:DMchkSD("MODELCTRL", "i_messwnsp", 0, "ISSEQNAME", "SQ_OPEN", "!=0")
    be:DMsetSD("TEXTCTL", nil, -1, "SWITCH", "TALKFONT05/font00/SET")
    -- Waits for a button. The number after GENERATE is a delay in frames: 2 for the first page and mostly 12 for
    -- later ones.
    be:DMsetSD("SELECTCTRL", "i_messky", 0, "GENERATE", 2)
    be:DMchkSD("MODELCTRL", "i_messky", 0, "ISRUN", "==0")
    be:DMchkSD("SELECTCTRL", "i_messky", 0, "ISEND", "==0")
    be:DMsetSD("TEXTCTL", nil, -1, "SWITCH", "TALKFONT05/font00/CLR")
    mswk67044 = "TALKFONT05/font00/I<2>"
    be:DMsetSD("TEXTCTL", nil, -1, "TEXTSET", mswk67044)
    be:DMsetSD("TEXTCTL", nil, -1, "SWITCH", "TALKFONT05/font00/SET")
    be:DMsetSD("SELECTCTRL", "i_messky", 0, "GENERATE", 12)
    be:DMchkSD("MODELCTRL", "i_messky", 0, "ISRUN", "==0")
    be:DMchkSD("SELECTCTRL", "i_messky", 0, "ISEND", "==0")
    be:DMsetSD("TEXTCTL", nil, -1, "SWITCH", "TALKFONT05/font00/CLR")
    mswk67045 = "TALKFONT05/font00/I<3>"
    be:DMsetSD("TEXTCTL", nil, -1, "TEXTSET", mswk67045)
    be:DMsetSD("TEXTCTL", nil, -1, "SWITCH", "TALKFONT05/font00/SET")
    be:DMsetSD("SELECTCTRL", "i_messky", 0, "GENERATE", 12)
    be:DMchkSD("MODELCTRL", "i_messky", 0, "ISRUN", "==0")
    be:DMchkSD("SELECTCTRL", "i_messky", 0, "ISEND", "==0")
    be:DMsetSD("TEXTCTL", nil, -1, "SWITCH", "TALKFONT05/font00/CLR")
    be:DMsetSD("MODELCTRL", "i_messwnsp", 0, "SQ_CLOSE")
    be:DMchkSD("MODELCTRL", "i_messwnsp", 0, "ISRUN", "!=0")
    -- Second window, two seconds later: using the technique Raise or a Raise Disk on a backup chip gives back all the
    -- BITS and some of the lost EXP.
    mswk67046 = "TALKFONT05/font00/I<4>"
    be:DMsetSD("MODELCTRL", "i_messwnsp", 0, "GENERATE", "SQ_OPEN", 120)
    be:DMchkSD("MODELCTRL", "i_messwnsp", 0, "ISRUN", "==0")
    be:DMchkSD("MODELCTRL", "i_messwnsp", 0, "ISSEQNAME", "SQ_OPEN", "!=0")
    be:DMsetSD("TEXTCTL", nil, -1, "TEXTSET", mswk67046)
    be:DMsetSD("TEXTCTL", nil, -1, "SWITCH", "TALKFONT05/font00/SET")
    be:DMsetSD("SELECTCTRL", "i_messky", 0, "GENERATE", 12)
    be:DMchkSD("MODELCTRL", "i_messky", 0, "ISRUN", "==0")
    be:DMchkSD("SELECTCTRL", "i_messky", 0, "ISEND", "==0")
    be:DMsetSD("TEXTCTL", nil, -1, "SWITCH", "TALKFONT05/font00/CLR")
    mswk67047 = "TALKFONT05/font00/I<5>"
    be:DMsetSD("TEXTCTL", nil, -1, "TEXTSET", mswk67047)
    be:DMsetSD("TEXTCTL", nil, -1, "SWITCH", "TALKFONT05/font00/SET")
    be:DMsetSD("SELECTCTRL", "i_messky", 0, "GENERATE", 12)
    be:DMchkSD("MODELCTRL", "i_messky", 0, "ISRUN", "==0")
    be:DMchkSD("SELECTCTRL", "i_messky", 0, "ISEND", "==0")
    be:DMsetSD("TEXTCTL", nil, -1, "SWITCH", "TALKFONT05/font00/CLR")
    be:DMsetSD("MODELCTRL", "i_messwnsp", 0, "SQ_CLOSE")
    -- Now the game over picture comes, and the explanation goes on over it.
    be:DMsetSD("MODELCTRL", "i_fadewn01", 0, "GENERATE", "SQ_GAMEOVER")
    be:DMchkSD("MODELCTRL", "i_fadewn01", 0, "ISRUN", "==0")
    be:DMchkSD("MODELCTRL", "i_fadewn01", 0, "ISSEQNAME", "SQ_GAMEOVER", "!=0")
    -- Third window: whoever falls again before fetching his chip loses the old chip for good; then a closing word.
    mswk67048 = "TALKFONT05/font00/I<6>"
    be:DMsetSD("MODELCTRL", "i_messwnsp", 0, "GENERATE", "SQ_OPEN")
    be:DMsetSD("TEXTCTL", nil, -1, "TEXTSET", mswk67048)
    be:DMchkSD("MODELCTRL", "i_messwnsp", 0, "ISRUN", "==0")
    be:DMchkSD("MODELCTRL", "i_messwnsp", 0, "ISSEQNAME", "SQ_OPEN", "==0")
    be:DMchkSD("MODELCTRL", "i_messwnsp", 0, "ISSEQNAME", "SQ_OPEN", "!=0")
    be:DMsetSD("TEXTCTL", nil, -1, "SWITCH", "TALKFONT05/font00/SET")
    be:DMsetSD("SELECTCTRL", "i_messky", 0, "GENERATE", 2)
    be:DMchkSD("MODELCTRL", "i_messky", 0, "ISRUN", "==0")
    be:DMchkSD("SELECTCTRL", "i_messky", 0, "ISEND", "==0")
    be:DMsetSD("TEXTCTL", nil, -1, "SWITCH", "TALKFONT05/font00/CLR")
    mswk67049 = "TALKFONT05/font00/I<7>"
    be:DMsetSD("TEXTCTL", nil, -1, "TEXTSET", mswk67049)
    be:DMsetSD("TEXTCTL", nil, -1, "SWITCH", "TALKFONT05/font00/SET")
    be:DMsetSD("SELECTCTRL", "i_messky", 0, "GENERATE", 12)
    be:DMchkSD("MODELCTRL", "i_messky", 0, "ISRUN", "==0")
    be:DMchkSD("SELECTCTRL", "i_messky", 0, "ISEND", "==0")
    be:DMsetSD("TEXTCTL", nil, -1, "SWITCH", "TALKFONT05/font00/CLR")
    mswk67050 = "TALKFONT05/font00/I<8>"
    be:DMsetSD("TEXTCTL", nil, -1, "TEXTSET", mswk67050)
    be:DMsetSD("TEXTCTL", nil, -1, "SWITCH", "TALKFONT05/font00/SET")
    be:DMsetSD("SELECTCTRL", "i_messky", 0, "GENERATE", 12)
    be:DMchkSD("MODELCTRL", "i_messky", 0, "ISRUN", "==0")
    be:DMchkSD("SELECTCTRL", "i_messky", 0, "ISEND", "==0")
    be:DMsetSD("TEXTCTL", nil, -1, "SWITCH", "TALKFONT05/font00/CLR")
    be:DMsetSD("MODELCTRL", "i_messwnsp", 0, "SQ_CLOSE")
    be:DMchkSD("MODELCTRL", "i_messwnsp", 0, "ISRUN", "!=0")
    be:DMsetSD("PLAYERPOINT", nil, -1, "SETGENERATEPOS", "I<0>", 1)
    be:DMsetSD("STAGECTL", nil, -1, "NEXTSTAGE", "stagML11", 1)
    be:DMrun()
else
    -- Any later defeat: after three seconds the game over picture, then one message that the team is sent to the Main
    -- Lobby.
    be:DMsetSD("MODELCTRL", "i_fadewn01", 0, "GENERATE", "SQ_GAMEOVER", 180)
    be:DMchkSD("MODELCTRL", "i_fadewn01", 0, "ISRUN", "==0")
    be:DMchkSD("MODELCTRL", "i_fadewn01", 0, "ISSEQNAME", "SQ_GAMEOVER", "!=0")
    be:DMsetSD("MODELCTRL", "i_messwn", 0, "GENERATE", "SQ_OPEN")
    be:DMsetSD("TEXTCTL", nil, -1, "TEXTSET", mswk62009)
    be:DMchkSD("MODELCTRL", "i_messwn", 0, "ISRUN", "==0")
    be:DMchkSD("MODELCTRL", "i_messwn", 0, "ISSEQNAME", "SQ_OPEN", "==0")
    be:DMchkSD("MODELCTRL", "i_messwn", 0, "ISSEQNAME", "SQ_OPEN", "!=0")
    be:DMsetSD("TEXTCTL", nil, -1, "SWITCH", "TALKFONT01/font00/SET")
    be:DMsetSD("SELECTCTRL", "i_messky", 0, "GENERATE", 2)
    be:DMchkSD("MODELCTRL", "i_messky", 0, "ISRUN", "==0")
    be:DMchkSD("SELECTCTRL", "i_messky", 0, "ISEND", "==0")
    be:DMsetSD("TEXTCTL", nil, -1, "SWITCH", "TALKFONT01/font00/CLR")
    be:DMsetSD("MODELCTRL", "i_messwn", 0, "SQ_CLOSE")
    be:DMchkSD("MODELCTRL", "i_messwn", 0, "ISRUN", "!=0")
    be:DMsetSD("PLAYERPOINT", nil, -1, "SETGENERATEPOS", "I<0>", 1)
    be:DMsetSD("STAGECTL", nil, -1, "NEXTSTAGE", "stagML11", 1)
    be:DMrun()
end
