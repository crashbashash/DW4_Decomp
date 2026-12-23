-- treasure01.lua
-- Ends the quest Barbarian Cave at the Digi-Elf who gave it, marks it done for the difficulty (426 normal, 433 hard,
-- 440 very hard) and pays Bits or a weapon by counter 0 (the quest's clock or points): from 900 up is the poorest
-- reward, 600 or less brings a weapon the first time. If player 1's Device Folder is full then, the quest flags are
-- set again, so that the reward can be fetched later.
mswk25092 = "TALKFONT02/font00/I<278>"
mswk25093 = "TALKFONT02/font00/I<279>"
mswk25094 = "TALKFONT01/font00/I<280>"
mswk25095 = "TALKFONT01/font00/I<281>"
mswk25096 = "TALKFONT01/font00/I<282>"
mswk25097 = "TALKFONT01/font00/I<283>"
mswk25386 = "TALKFONT01/font00/I<284>"
mswk25387 = "TALKFONT01/font00/I<285>"
mswk25388 = "TALKFONT01/font00/I<286>"
mswk25389 = "TALKFONT01/font00/I<287>"
mswk25390 = "TALKFONT01/font00/I<288>"
mswk25391 = "TALKFONT01/font00/I<289>"
mswk25392 = "TALKFONT01/font00/I<290>"
mswk25393 = "TALKFONT01/font00/I<291>"
mswk25394 = "TALKFONT01/font00/I<292>"
mswk25395 = "TALKFONT01/font00/I<293>"
mswk25396 = "TALKFONT01/font00/I<294>"
mswk25397 = "TALKFONT01/font00/I<295>"
mswk25098 = "TALKFONT01/font00/I<296>"
mswk25099 = "TALKFONT01/font00/I<297>"
mswk25100 = "TALKFONT01/font00/I<298>"
mswk25101 = "TALKFONT01/font00/I<299>"
mswk25102 = "TALKFONT01/font00/I<300>"
mswk25103 = "TALKFONT01/font00/I<301>"
mswk25104 = "TALKFONT01/font00/I<302>"
mswk25105 = "TALKFONT01/font00/I<303>"
mswk25106 = "TALKFONT01/font00/I<304>"
mswk25107 = "TALKFONT01/font00/I<305>"
mswk25108 = "TALKFONT01/font00/I<306>"
mswk25109 = "TALKFONT01/font00/I<307>"
mswk25110 = "TALKFONT01/font00/I<281>"
mswk25111 = "TALKFONT01/font00/I<308>"
mswk25112 = "TALKFONT01/font00/I<309>"
mswk25113 = "TALKFONT01/font00/I<310>"
mswk25114 = "TALKFONT01/font00/I<311>"
mswk25115 = "TALKFONT01/font00/I<312>"
mswk25116 = "TALKFONT01/font00/I<313>"
mswk25117 = "TALKFONT01/font00/I<314>"
mswk25118 = "TALKFONT01/font00/I<315>"
mswk25119 = "TALKFONT01/font00/I<316>"
mswk25120 = "TALKFONT01/font00/I<317>"
mswk25121 = "TALKFONT01/font00/I<318>"
mswk25122 = "TALKFONT01/font00/I<319>"
mswk25123 = "TALKFONT01/font00/I<320>"
mswk25124 = "TALKFONT01/font00/I<321>"
mswk25125 = "TALKFONT01/font00/I<322>"
mswk25126 = "TALKFONT01/font00/I<323>"
mswk25127 = "TALKFONT01/font00/I<324>"
mswk25128 = "TALKFONT01/font00/I<325>"
mswk25129 = "TALKFONT01/font00/I<309>"
mswk25130 = "TALKFONT01/font00/I<326>"
mswk25131 = "TALKFONT01/font00/I<327>"
mswk25132 = "TALKFONT01/font00/I<328>"
mswk25133 = "TALKFONT01/font00/I<329>"
mswk25134 = "TALKFONT01/font00/I<330>"
mswk25135 = "TALKFONT01/font00/I<331>"
mswk25136 = "TALKFONT01/font00/I<332>"
mswk25137 = "TALKFONT01/font00/I<333>"
mswk25138 = "TALKFONT01/font00/I<334>"
mswk25139 = "TALKFONT01/font00/I<335>"
mswk25140 = "TALKFONT01/font00/I<336>"
mswk25141 = "TALKFONT01/font00/I<337>"
mswk25142 = "TALKFONT01/font00/I<338>"
mswk25143 = "TALKFONT01/font00/I<339>"
mswk25144 = "TALKFONT01/font00/I<340>"
mswk25145 = "TALKFONT01/font00/I<341>"
mswk25146 = "TALKFONT02/font00/I<342>"
mswk25147 = "TALKFONT02/font00/I<343>"
mswk25374 = "TALKFONT01/font00/I<344>"
mswk25375 = "TALKFONT01/font00/I<345>"
mswk25376 = "TALKFONT01/font00/I<346>"
mswk25377 = "TALKFONT01/font00/I<347>"
mswk25378 = "TALKFONT01/font00/I<348>"
mswk25379 = "TALKFONT01/font00/I<349>"
mswk25380 = "TALKFONT01/font00/I<350>"
mswk25381 = "TALKFONT01/font00/I<351>"
mswk25382 = "TALKFONT01/font00/I<352>"
mswk25383 = "TALKFONT01/font00/I<353>"
mswk25384 = "TALKFONT01/font00/I<354>"
mswk25385 = "TALKFONT01/font00/I<355>"
-- The quest is over: 409 and 424 quest in progress, 376 Barbarian Cave under way, 384 its middle reached, 571 quest
-- in progress (first Digi-Elf then speaks only two lines).
be:FLGset(409, 0)
be:FLGset(376, 0)
be:FLGset(384, 0)
be:FLGset(571, 0)
be:FLGset(424, 0)
-- The lobby device g_cytrerp2 works again; it is off while flag 424 (quest in progress) is on, and so is the exit to
-- stagML02.
be:sd("MODELCTRL", "g_cytrerp2", 0, "SQ_POWERON")
funcCloseMessage("talk", "n_digilfm", "デジルフ", 1, "noturn")
-- Normal difficulty. Counter 0 decides the reward: 900 or more 100 Bits, 601 to 899 500 Bits, 600 or less a weapon.
if be:SYSgetDifficulty() == 0 then
    if be:COUNTERget(0) >= 900 then
        -- Quest done on normal; start.lua copies this to flag 928 when the lobby is set up.
        be:FLGset(426, 1)
        -- 416 to 420 are marks of the quest givers' talks, 416 to 418 set by the talks of the other quests. No script
        -- of this stage asks for them.
        be:FLGset(416, 0)
        be:FLGset(417, 0)
        be:FLGset(418, 0)
        be:FLGset(419, 0)
        be:FLGset(420, 0)
        -- Bits for players 1 to 4; it is not checked who plays.
        be:SYSctlBit("ADD", 0, 100)
        be:SYSctlBit("ADD", 1, 100)
        be:SYSctlBit("ADD", 2, 100)
        be:SYSctlBit("ADD", 3, 100)
        -- A jingle and the message about the reward; then the players' displays and the lobby's sounds come back. The
        -- same in every branch below that pays a reward.
        be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
        funcOpenMessage("mess")
        funcOneMessage(mswk25094)
        funcCloseMessage("mess", "n_digilfm", "デジルフ", 1)
        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
        be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
        be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
    elseif be:COUNTERget(0) > 600 then
        be:FLGset(426, 1)
        be:FLGset(416, 0)
        be:FLGset(417, 0)
        be:FLGset(418, 0)
        be:FLGset(419, 0)
        be:FLGset(420, 0)
        be:SYSctlBit("ADD", 0, 500)
        be:SYSctlBit("ADD", 1, 500)
        be:SYSctlBit("ADD", 2, 500)
        be:SYSctlBit("ADD", 3, 500)
        be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
        funcOpenMessage("mess")
        funcOneMessage(mswk25095)
        funcCloseMessage("mess", "n_digilfm", "デジルフ", 1)
        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
        be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
        be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
    elseif be:COUNTERget(0) >= 0 then
        -- 509: the weapon for normal has already been given. Later times bring 1500 Bits for each player instead.
        if be:FLGisOn(509) == 0 then
            -- Player 1's Device Folder is full: no weapon yet, the Digi-Elf asks to make room and to come back.
            if be:SYSctlDeviceFolder("ISMAX", 0, 0, 0, 0, 0) == 1 then
                -- What g_IFLG08 stands for is not known; it is only set here.
                g_IFLG08 = 0
                if be:SYSgetPlayerNinzu() == 1 then
                    funcOpenMessage("talk", "n_digilfm", "デジルフ", 1)
                    funcOneMessage(mswk25092)
                    funcOneMessage(mswk25093)
                    funcCloseMessage("talk", "n_digilfm", "デジルフ", 1)
                    be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                    be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                    -- Puts the quest back to in progress with its middle reached (384), so that the reward is still
                    -- due; g_cytrerp2 goes off again.
                    be:FLGset(409, 1)
                    be:FLGset(376, 1)
                    be:FLGset(384, 1)
                    be:FLGset(571, 1)
                    be:FLGset(415, 0)
                    be:FLGset(424, 1)
                    be:sd("MODELCTRL", "g_cytrerp2", 0, "SQ_POWEROF")
                -- The same with several players; the words then speak of the team leader's folder, which is player
                -- 1's.
                elseif be:SYSgetPlayerNinzu() >= 2 then
                    funcOpenMessage("talk", "n_digilfm", "デジルフ", 1)
                    funcOneMessage(mswk25146)
                    funcOneMessage(mswk25147)
                    funcCloseMessage("talk", "n_digilfm", "デジルフ", 1)
                    be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                    be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                    be:FLGset(409, 1)
                    be:FLGset(376, 1)
                    be:FLGset(384, 1)
                    be:FLGset(571, 1)
                    be:FLGset(415, 0)
                    be:FLGset(424, 1)
                    be:sd("MODELCTRL", "g_cytrerp2", 0, "SQ_POWEROF")
                end
            elseif be:SYSctlDeviceFolder("ISMAX", 0, 0, 0, 0, 0) == 0 then
                be:FLGset(416, 0)
                be:FLGset(417, 0)
                be:FLGset(418, 0)
                be:FLGset(419, 0)
                be:FLGset(420, 0)
                -- Remembers that the weapon for normal has been given, and marks the quest as done.
                be:FLGset(509, 1)
                be:FLGset(426, 1)
                if be:SYSgetPlayerNinzu() == 1 then
                    -- Which weapon depends on player 1's present form: six groups of forms, one weapon for each.
                    if be:SYSgetPlayerName(0) == "p_agumon" or be:SYSgetPlayerName(0) == "p_hekabut" or be:SYSgetPlayerName(0) == "p_susanoo" then
                        -- Gives player 1 a weapon: row 0 of the weapon table, revision 20, 1 socket. Here the Battle
                        -- Hawk; the other rows are the weapons of the other groups.
                        be:SYSctlDeviceFolder("SET", 0, "weapon", 0, 20, 1)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                        funcOpenMessage("mess")
                        funcOneMessage(mswk25386)
                        funcCloseMessage("mess", "n_digilfm", "デジルフ", 1)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
                    elseif be:SYSgetPlayerName(0) == "p_vmon" or be:SYSgetPlayerName(0) == "p_weregaru" or be:SYSgetPlayerName(0) == "p_impdrapm" then
                        be:SYSctlDeviceFolder("SET", 0, "weapon", 25, 20, 1)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                        funcOpenMessage("mess")
                        funcOneMessage(mswk25387)
                        funcCloseMessage("mess", "n_digilfm", "デジルフ", 1)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
                    elseif be:SYSgetPlayerName(0) == "p_girumon" or be:SYSgetPlayerName(0) == "p_angelr" or be:SYSgetPlayerName(0) == "p_dukecrim" then
                        be:SYSctlDeviceFolder("SET", 0, "weapon", 50, 20, 1)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                        funcOpenMessage("mess")
                        funcOneMessage(mswk25388)
                        funcCloseMessage("mess", "n_digilfm", "デジルフ", 1)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
                    elseif be:SYSgetPlayerName(0) == "p_dorumon" or be:SYSgetPlayerName(0) == "p_alpha" then
                        be:SYSctlDeviceFolder("SET", 0, "weapon", 75, 20, 1)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                        funcOpenMessage("mess")
                        funcOneMessage(mswk25389)
                        funcCloseMessage("mess", "n_digilfm", "デジルフ", 1)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
                    elseif be:SYSgetPlayerName(0) == "p_beelzeb" or be:SYSgetPlayerName(0) == "p_impdrafm" or be:SYSgetPlayerName(0) == "p_metalgaru" then
                        be:SYSctlDeviceFolder("SET", 0, "weapon", 200, 20, 1)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                        funcOpenMessage("mess")
                        funcOneMessage(mswk25390)
                        funcCloseMessage("mess", "n_digilfm", "デジルフ", 1)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
                    elseif be:SYSgetPlayerName(0) == "p_wargrey" or be:SYSgetPlayerName(0) == "p_bwargrey" then
                        be:SYSctlDeviceFolder("SET", 0, "weapon", 175, 20, 1)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                        funcOpenMessage("mess")
                        funcOneMessage(mswk25391)
                        funcCloseMessage("mess", "n_digilfm", "デジルフ", 1)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
                    end
                -- With several players only player 1 gets the weapon; players 2 to 4 get 1500 Bits each.
                elseif be:SYSgetPlayerNinzu() >= 2 then
                    if be:SYSgetPlayerName(0) == "p_agumon" or be:SYSgetPlayerName(0) == "p_hekabut" or be:SYSgetPlayerName(0) == "p_susanoo" then
                        be:SYSctlDeviceFolder("SET", 0, "weapon", 0, 20, 1)
                        be:SYSctlBit("ADD", 1, 1500)
                        be:SYSctlBit("ADD", 2, 1500)
                        be:SYSctlBit("ADD", 3, 1500)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                        funcOpenMessage("mess")
                        funcOneMessage(mswk25392)
                        funcOneMessage(mswk25097)
                        funcCloseMessage("mess", "n_digilfm", "デジルフ", 1)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
                    elseif be:SYSgetPlayerName(0) == "p_vmon" or be:SYSgetPlayerName(0) == "p_weregaru" or be:SYSgetPlayerName(0) == "p_impdrapm" then
                        be:SYSctlDeviceFolder("SET", 0, "weapon", 25, 20, 1)
                        be:SYSctlBit("ADD", 1, 1500)
                        be:SYSctlBit("ADD", 2, 1500)
                        be:SYSctlBit("ADD", 3, 1500)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                        funcOpenMessage("mess")
                        funcOneMessage(mswk25393)
                        funcOneMessage(mswk25097)
                        funcCloseMessage("mess", "n_digilfm", "デジルフ", 1)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
                    elseif be:SYSgetPlayerName(0) == "p_girumon" or be:SYSgetPlayerName(0) == "p_angelr" or be:SYSgetPlayerName(0) == "p_dukecrim" then
                        be:SYSctlDeviceFolder("SET", 0, "weapon", 50, 20, 1)
                        be:SYSctlBit("ADD", 1, 1500)
                        be:SYSctlBit("ADD", 2, 1500)
                        be:SYSctlBit("ADD", 3, 1500)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                        funcOpenMessage("mess")
                        funcOneMessage(mswk25394)
                        funcOneMessage(mswk25097)
                        funcCloseMessage("mess", "n_digilfm", "デジルフ", 1)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
                    elseif be:SYSgetPlayerName(0) == "p_dorumon" or be:SYSgetPlayerName(0) == "p_alpha" then
                        be:SYSctlDeviceFolder("SET", 0, "weapon", 75, 20, 1)
                        be:SYSctlBit("ADD", 1, 1500)
                        be:SYSctlBit("ADD", 2, 1500)
                        be:SYSctlBit("ADD", 3, 1500)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                        funcOpenMessage("mess")
                        funcOneMessage(mswk25395)
                        funcOneMessage(mswk25097)
                        funcCloseMessage("mess", "n_digilfm", "デジルフ", 1)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
                    elseif be:SYSgetPlayerName(0) == "p_beelzeb" or be:SYSgetPlayerName(0) == "p_impdrafm" or be:SYSgetPlayerName(0) == "p_metalgaru" then
                        be:SYSctlDeviceFolder("SET", 0, "weapon", 200, 20, 1)
                        be:SYSctlBit("ADD", 1, 1500)
                        be:SYSctlBit("ADD", 2, 1500)
                        be:SYSctlBit("ADD", 3, 1500)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                        funcOpenMessage("mess")
                        funcOneMessage(mswk25396)
                        funcOneMessage(mswk25097)
                        funcCloseMessage("mess", "n_digilfm", "デジルフ", 1)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
                    elseif be:SYSgetPlayerName(0) == "p_wargrey" or be:SYSgetPlayerName(0) == "p_bwargrey" then
                        be:SYSctlDeviceFolder("SET", 0, "weapon", 175, 20, 1)
                        be:SYSctlBit("ADD", 1, 1500)
                        be:SYSctlBit("ADD", 2, 1500)
                        be:SYSctlBit("ADD", 3, 1500)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                        funcOpenMessage("mess")
                        funcOneMessage(mswk25397)
                        funcOneMessage(mswk25097)
                        funcCloseMessage("mess", "n_digilfm", "デジルフ", 1)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
                    end
                end
            end
        -- Weapon already given on an earlier run: Bits for everybody instead.
        elseif be:FLGisOn(509) == 1 then
            be:SYSctlBit("ADD", 0, 1500)
            be:SYSctlBit("ADD", 1, 1500)
            be:SYSctlBit("ADD", 2, 1500)
            be:SYSctlBit("ADD", 3, 1500)
            be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
            funcOpenMessage("mess")
            funcOneMessage(mswk25096)
            funcCloseMessage("mess", "n_digilfm", "デジルフ", 1)
            be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
            be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
            be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
            be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
        end
    end
-- Hard difficulty: 900 or more 500 Bits, 601 to 899 2500 Bits, exactly 600 the best weapon, below 600 a lesser one.
elseif be:SYSgetDifficulty() == 1 then
    if be:COUNTERget(0) >= 900 then
        be:FLGset(416, 0)
        be:FLGset(417, 0)
        be:FLGset(418, 0)
        be:FLGset(419, 0)
        be:FLGset(420, 0)
        -- Quest done on hard; start.lua copies this to flag 929.
        be:FLGset(433, 1)
        be:SYSctlBit("ADD", 0, 500)
        be:SYSctlBit("ADD", 1, 500)
        be:SYSctlBit("ADD", 2, 500)
        be:SYSctlBit("ADD", 3, 500)
        be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
        funcOpenMessage("mess")
        funcOneMessage(mswk25110)
        funcCloseMessage("mess", "n_digilfm", "デジルフ", 1)
        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
        be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
        be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
    elseif be:COUNTERget(0) > 600 then
        be:FLGset(416, 0)
        be:FLGset(417, 0)
        be:FLGset(418, 0)
        be:FLGset(419, 0)
        be:FLGset(420, 0)
        be:FLGset(433, 1)
        be:SYSctlBit("ADD", 0, 2500)
        be:SYSctlBit("ADD", 1, 2500)
        be:SYSctlBit("ADD", 2, 2500)
        be:SYSctlBit("ADD", 3, 2500)
        be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
        funcOpenMessage("mess")
        funcOneMessage(mswk25111)
        funcCloseMessage("mess", "n_digilfm", "デジルフ", 1)
        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
        be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
        be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
    -- Exactly 600 is the best result. Flag 510: this weapon has already been given; then 10000 Bits each instead.
    elseif be:COUNTERget(0) == 600 then
        if be:FLGisOn(510) == 0 then
            if be:SYSctlDeviceFolder("ISMAX", 0, 0, 0, 0, 0) == 1 then
                g_IFLG08 = 0
                if be:SYSgetPlayerNinzu() == 1 then
                    funcOpenMessage("talk", "n_digilfm", "デジルフ", 1)
                    funcOneMessage(mswk25092)
                    funcOneMessage(mswk25093)
                    funcCloseMessage("talk", "n_digilfm", "デジルフ", 1)
                    be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                    be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                    be:FLGset(409, 1)
                    be:FLGset(376, 1)
                    be:FLGset(384, 1)
                    be:FLGset(571, 1)
                    be:FLGset(415, 0)
                    be:FLGset(424, 1)
                    be:sd("MODELCTRL", "g_cytrerp2", 0, "SQ_POWEROF")
                elseif be:SYSgetPlayerNinzu() >= 2 then
                    funcOpenMessage("talk", "n_digilfm", "デジルフ", 1)
                    funcOneMessage(mswk25146)
                    funcOneMessage(mswk25147)
                    funcCloseMessage("talk", "n_digilfm", "デジルフ", 1)
                    be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                    be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                    be:FLGset(409, 1)
                    be:FLGset(376, 1)
                    be:FLGset(384, 1)
                    be:FLGset(571, 1)
                    be:FLGset(415, 0)
                    be:FLGset(424, 1)
                    be:sd("MODELCTRL", "g_cytrerp2", 0, "SQ_POWEROF")
                end
            elseif be:SYSctlDeviceFolder("ISMAX", 0, 0, 0, 0, 0) == 0 then
                be:FLGset(416, 0)
                be:FLGset(417, 0)
                be:FLGset(418, 0)
                be:FLGset(419, 0)
                be:FLGset(420, 0)
                be:FLGset(510, 1)
                be:FLGset(433, 1)
                if be:SYSgetPlayerNinzu() == 1 then
                    if be:SYSgetPlayerName(0) == "p_agumon" or be:SYSgetPlayerName(0) == "p_hekabut" or be:SYSgetPlayerName(0) == "p_susanoo" then
                        -- The better weapon of the group: revision 46, 2 sockets. Only with two or more players, in
                        -- the branch further down, do players 2 to 4 get 10000 Bits each.
                        be:SYSctlDeviceFolder("SET", 0, "weapon", 14, 46, 2)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                        funcOpenMessage("mess")
                        funcOneMessage(mswk25098)
                        funcCloseMessage("mess", "n_digilfm", "デジルフ", 1)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
                    elseif be:SYSgetPlayerName(0) == "p_vmon" or be:SYSgetPlayerName(0) == "p_weregaru" or be:SYSgetPlayerName(0) == "p_impdrapm" then
                        be:SYSctlDeviceFolder("SET", 0, "weapon", 39, 46, 2)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                        funcOpenMessage("mess")
                        funcOneMessage(mswk25099)
                        funcCloseMessage("mess", "n_digilfm", "デジルフ", 1)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
                    elseif be:SYSgetPlayerName(0) == "p_girumon" or be:SYSgetPlayerName(0) == "p_angelr" or be:SYSgetPlayerName(0) == "p_dukecrim" then
                        be:SYSctlDeviceFolder("SET", 0, "weapon", 64, 46, 2)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                        funcOpenMessage("mess")
                        funcOneMessage(mswk25100)
                        funcCloseMessage("mess", "n_digilfm", "デジルフ", 1)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
                    elseif be:SYSgetPlayerName(0) == "p_dorumon" or be:SYSgetPlayerName(0) == "p_alpha" then
                        be:SYSctlDeviceFolder("SET", 0, "weapon", 89, 46, 2)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                        funcOpenMessage("mess")
                        funcOneMessage(mswk25101)
                        funcCloseMessage("mess", "n_digilfm", "デジルフ", 1)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
                    elseif be:SYSgetPlayerName(0) == "p_beelzeb" or be:SYSgetPlayerName(0) == "p_impdrafm" or be:SYSgetPlayerName(0) == "p_metalgaru" then
                        be:SYSctlDeviceFolder("SET", 0, "weapon", 213, 46, 2)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                        funcOpenMessage("mess")
                        funcOneMessage(mswk25102)
                        funcCloseMessage("mess", "n_digilfm", "デジルフ", 1)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
                    elseif be:SYSgetPlayerName(0) == "p_wargrey" or be:SYSgetPlayerName(0) == "p_bwargrey" then
                        be:SYSctlDeviceFolder("SET", 0, "weapon", 188, 46, 2)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                        funcOpenMessage("mess")
                        funcOneMessage(mswk25103)
                        funcCloseMessage("mess", "n_digilfm", "デジルフ", 1)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
                    end
                elseif be:SYSgetPlayerNinzu() >= 2 then
                    if be:SYSgetPlayerName(0) == "p_agumon" or be:SYSgetPlayerName(0) == "p_hekabut" or be:SYSgetPlayerName(0) == "p_susanoo" then
                        be:SYSctlDeviceFolder("SET", 0, "weapon", 14, 46, 2)
                        be:SYSctlBit("ADD", 1, 10000)
                        be:SYSctlBit("ADD", 2, 10000)
                        be:SYSctlBit("ADD", 3, 10000)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                        funcOpenMessage("mess")
                        funcOneMessage(mswk25104)
                        funcOneMessage(mswk25115)
                        funcCloseMessage("mess", "n_digilfm", "デジルフ", 1)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
                    elseif be:SYSgetPlayerName(0) == "p_vmon" or be:SYSgetPlayerName(0) == "p_weregaru" or be:SYSgetPlayerName(0) == "p_impdrapm" then
                        be:SYSctlDeviceFolder("SET", 0, "weapon", 39, 46, 2)
                        be:SYSctlBit("ADD", 1, 10000)
                        be:SYSctlBit("ADD", 2, 10000)
                        be:SYSctlBit("ADD", 3, 10000)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                        funcOpenMessage("mess")
                        funcOneMessage(mswk25105)
                        funcOneMessage(mswk25115)
                        funcCloseMessage("mess", "n_digilfm", "デジルフ", 1)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
                    elseif be:SYSgetPlayerName(0) == "p_girumon" or be:SYSgetPlayerName(0) == "p_angelr" or be:SYSgetPlayerName(0) == "p_dukecrim" then
                        be:SYSctlDeviceFolder("SET", 0, "weapon", 64, 46, 2)
                        be:SYSctlBit("ADD", 1, 10000)
                        be:SYSctlBit("ADD", 2, 10000)
                        be:SYSctlBit("ADD", 3, 10000)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                        funcOpenMessage("mess")
                        funcOneMessage(mswk25106)
                        funcOneMessage(mswk25115)
                        funcCloseMessage("mess", "n_digilfm", "デジルフ", 1)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
                    elseif be:SYSgetPlayerName(0) == "p_dorumon" or be:SYSgetPlayerName(0) == "p_alpha" then
                        be:SYSctlDeviceFolder("SET", 0, "weapon", 89, 46, 2)
                        be:SYSctlBit("ADD", 1, 10000)
                        be:SYSctlBit("ADD", 2, 10000)
                        be:SYSctlBit("ADD", 3, 10000)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                        funcOpenMessage("mess")
                        funcOneMessage(mswk25107)
                        funcOneMessage(mswk25115)
                        funcCloseMessage("mess", "n_digilfm", "デジルフ", 1)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
                    elseif be:SYSgetPlayerName(0) == "p_beelzeb" or be:SYSgetPlayerName(0) == "p_impdrafm" or be:SYSgetPlayerName(0) == "p_metalgaru" then
                        be:SYSctlDeviceFolder("SET", 0, "weapon", 213, 46, 2)
                        be:SYSctlBit("ADD", 1, 10000)
                        be:SYSctlBit("ADD", 2, 10000)
                        be:SYSctlBit("ADD", 3, 10000)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                        funcOpenMessage("mess")
                        funcOneMessage(mswk25108)
                        funcOneMessage(mswk25115)
                        funcCloseMessage("mess", "n_digilfm", "デジルフ", 1)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
                    elseif be:SYSgetPlayerName(0) == "p_wargrey" or be:SYSgetPlayerName(0) == "p_bwargrey" then
                        be:SYSctlDeviceFolder("SET", 0, "weapon", 188, 46, 2)
                        be:SYSctlBit("ADD", 1, 10000)
                        be:SYSctlBit("ADD", 2, 10000)
                        be:SYSctlBit("ADD", 3, 10000)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                        funcOpenMessage("mess")
                        funcOneMessage(mswk25109)
                        funcOneMessage(mswk25115)
                        funcCloseMessage("mess", "n_digilfm", "デジルフ", 1)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
                    end
                end
            end
        elseif be:FLGisOn(510) == 1 then
            be:SYSctlBit("ADD", 0, 10000)
            be:SYSctlBit("ADD", 1, 10000)
            be:SYSctlBit("ADD", 2, 10000)
            be:SYSctlBit("ADD", 3, 10000)
            be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
            funcOpenMessage("mess")
            funcOneMessage(mswk25113)
            funcCloseMessage("mess", "n_digilfm", "デジルフ", 1)
            be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
            be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
            be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
            be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
        end
    -- Below 600 on hard. Flag 511: this weapon has already been given; then 5000 Bits each instead.
    elseif be:COUNTERget(0) >= 0 then
        if be:FLGisOn(511) == 0 then
            if be:SYSctlDeviceFolder("ISMAX", 0, 0, 0, 0, 0) == 1 then
                g_IFLG08 = 0
                if be:SYSgetPlayerNinzu() == 1 then
                    funcOpenMessage("talk", "n_digilfm", "デジルフ", 1)
                    funcOneMessage(mswk25092)
                    funcOneMessage(mswk25093)
                    funcCloseMessage("talk", "n_digilfm", "デジルフ", 1)
                    be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                    be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                    be:FLGset(409, 1)
                    be:FLGset(376, 1)
                    be:FLGset(384, 1)
                    be:FLGset(571, 1)
                    be:FLGset(415, 0)
                    be:FLGset(424, 1)
                    be:sd("MODELCTRL", "g_cytrerp2", 0, "SQ_POWEROF")
                elseif be:SYSgetPlayerNinzu() >= 2 then
                    funcOpenMessage("talk", "n_digilfm", "デジルフ", 1)
                    funcOneMessage(mswk25146)
                    funcOneMessage(mswk25147)
                    funcCloseMessage("talk", "n_digilfm", "デジルフ", 1)
                    be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                    be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                    be:FLGset(409, 1)
                    be:FLGset(376, 1)
                    be:FLGset(384, 1)
                    be:FLGset(571, 1)
                    be:FLGset(415, 0)
                    be:FLGset(424, 1)
                    be:sd("MODELCTRL", "g_cytrerp2", 0, "SQ_POWEROF")
                end
            elseif be:SYSctlDeviceFolder("ISMAX", 0, 0, 0, 0, 0) == 0 then
                be:FLGset(416, 0)
                be:FLGset(417, 0)
                be:FLGset(418, 0)
                be:FLGset(419, 0)
                be:FLGset(420, 0)
                be:FLGset(511, 1)
                be:FLGset(433, 1)
                if be:SYSgetPlayerNinzu() == 1 then
                    if be:SYSgetPlayerName(0) == "p_agumon" or be:SYSgetPlayerName(0) == "p_hekabut" or be:SYSgetPlayerName(0) == "p_susanoo" then
                        -- The lesser weapon of the group: revision 20, 2 sockets. Only with two or more players, in
                        -- the branch further down, do players 2 to 4 get 5000 Bits each.
                        be:SYSctlDeviceFolder("SET", 0, "weapon", 12, 20, 2)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                        funcOpenMessage("mess")
                        funcOneMessage(mswk25116)
                        funcCloseMessage("mess", "n_digilfm", "デジルフ", 1)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
                    elseif be:SYSgetPlayerName(0) == "p_vmon" or be:SYSgetPlayerName(0) == "p_weregaru" or be:SYSgetPlayerName(0) == "p_impdrapm" then
                        be:SYSctlDeviceFolder("SET", 0, "weapon", 37, 20, 2)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                        funcOpenMessage("mess")
                        funcOneMessage(mswk25117)
                        funcCloseMessage("mess", "n_digilfm", "デジルフ", 1)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
                    elseif be:SYSgetPlayerName(0) == "p_girumon" or be:SYSgetPlayerName(0) == "p_angelr" or be:SYSgetPlayerName(0) == "p_dukecrim" then
                        be:SYSctlDeviceFolder("SET", 0, "weapon", 62, 20, 2)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                        funcOpenMessage("mess")
                        funcOneMessage(mswk25118)
                        funcCloseMessage("mess", "n_digilfm", "デジルフ", 1)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
                    elseif be:SYSgetPlayerName(0) == "p_dorumon" or be:SYSgetPlayerName(0) == "p_alpha" then
                        be:SYSctlDeviceFolder("SET", 0, "weapon", 87, 20, 2)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                        funcOpenMessage("mess")
                        funcOneMessage(mswk25119)
                        funcCloseMessage("mess", "n_digilfm", "デジルフ", 1)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
                    elseif be:SYSgetPlayerName(0) == "p_beelzeb" or be:SYSgetPlayerName(0) == "p_impdrafm" or be:SYSgetPlayerName(0) == "p_metalgaru" then
                        be:SYSctlDeviceFolder("SET", 0, "weapon", 212, 20, 2)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                        funcOpenMessage("mess")
                        funcOneMessage(mswk25120)
                        funcCloseMessage("mess", "n_digilfm", "デジルフ", 1)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
                    elseif be:SYSgetPlayerName(0) == "p_wargrey" or be:SYSgetPlayerName(0) == "p_bwargrey" then
                        be:SYSctlDeviceFolder("SET", 0, "weapon", 187, 20, 2)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                        funcOpenMessage("mess")
                        funcOneMessage(mswk25121)
                        funcCloseMessage("mess", "n_digilfm", "デジルフ", 1)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
                    end
                elseif be:SYSgetPlayerNinzu() >= 2 then
                    if be:SYSgetPlayerName(0) == "p_agumon" or be:SYSgetPlayerName(0) == "p_hekabut" or be:SYSgetPlayerName(0) == "p_susanoo" then
                        be:SYSctlDeviceFolder("SET", 0, "weapon", 12, 20, 2)
                        be:SYSctlBit("ADD", 1, 5000)
                        be:SYSctlBit("ADD", 2, 5000)
                        be:SYSctlBit("ADD", 3, 5000)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                        funcOpenMessage("mess")
                        funcOneMessage(mswk25122)
                        funcOneMessage(mswk25114)
                        funcCloseMessage("mess", "n_digilfm", "デジルフ", 1)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
                    elseif be:SYSgetPlayerName(0) == "p_vmon" or be:SYSgetPlayerName(0) == "p_weregaru" or be:SYSgetPlayerName(0) == "p_impdrapm" then
                        be:SYSctlDeviceFolder("SET", 0, "weapon", 37, 20, 2)
                        be:SYSctlBit("ADD", 1, 5000)
                        be:SYSctlBit("ADD", 2, 5000)
                        be:SYSctlBit("ADD", 3, 5000)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                        funcOpenMessage("mess")
                        funcOneMessage(mswk25123)
                        funcOneMessage(mswk25114)
                        funcCloseMessage("mess", "n_digilfm", "デジルフ", 1)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
                    elseif be:SYSgetPlayerName(0) == "p_girumon" or be:SYSgetPlayerName(0) == "p_angelr" or be:SYSgetPlayerName(0) == "p_dukecrim" then
                        be:SYSctlDeviceFolder("SET", 0, "weapon", 62, 20, 2)
                        be:SYSctlBit("ADD", 1, 5000)
                        be:SYSctlBit("ADD", 2, 5000)
                        be:SYSctlBit("ADD", 3, 5000)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                        funcOpenMessage("mess")
                        funcOneMessage(mswk25124)
                        funcOneMessage(mswk25114)
                        funcCloseMessage("mess", "n_digilfm", "デジルフ", 1)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
                    elseif be:SYSgetPlayerName(0) == "p_dorumon" or be:SYSgetPlayerName(0) == "p_alpha" then
                        be:SYSctlDeviceFolder("SET", 0, "weapon", 87, 20, 2)
                        be:SYSctlBit("ADD", 1, 5000)
                        be:SYSctlBit("ADD", 2, 5000)
                        be:SYSctlBit("ADD", 3, 5000)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                        funcOpenMessage("mess")
                        funcOneMessage(mswk25125)
                        funcOneMessage(mswk25114)
                        funcCloseMessage("mess", "n_digilfm", "デジルフ", 1)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
                    elseif be:SYSgetPlayerName(0) == "p_beelzeb" or be:SYSgetPlayerName(0) == "p_impdrafm" or be:SYSgetPlayerName(0) == "p_metalgaru" then
                        be:SYSctlDeviceFolder("SET", 0, "weapon", 212, 20, 2)
                        be:SYSctlBit("ADD", 1, 5000)
                        be:SYSctlBit("ADD", 2, 5000)
                        be:SYSctlBit("ADD", 3, 5000)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                        funcOpenMessage("mess")
                        funcOneMessage(mswk25126)
                        funcOneMessage(mswk25114)
                        funcCloseMessage("mess", "n_digilfm", "デジルフ", 1)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
                    elseif be:SYSgetPlayerName(0) == "p_wargrey" or be:SYSgetPlayerName(0) == "p_bwargrey" then
                        be:SYSctlDeviceFolder("SET", 0, "weapon", 187, 20, 2)
                        be:SYSctlBit("ADD", 1, 5000)
                        be:SYSctlBit("ADD", 2, 5000)
                        be:SYSctlBit("ADD", 3, 5000)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                        funcOpenMessage("mess")
                        funcOneMessage(mswk25127)
                        funcOneMessage(mswk25114)
                        funcCloseMessage("mess", "n_digilfm", "デジルフ", 1)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
                    end
                end
            end
        elseif be:FLGisOn(511) == 1 then
            be:SYSctlBit("ADD", 0, 5000)
            be:SYSctlBit("ADD", 1, 5000)
            be:SYSctlBit("ADD", 2, 5000)
            be:SYSctlBit("ADD", 3, 5000)
            be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
            funcOpenMessage("mess")
            funcOneMessage(mswk25112)
            funcCloseMessage("mess", "n_digilfm", "デジルフ", 1)
            be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
            be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
            be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
            be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
        end
    end
-- Very hard difficulty: 900 or more 2000 Bits, 601 to 899 5000 Bits, exactly 600 the best weapon.
elseif be:SYSgetDifficulty() == 2 then
    if be:COUNTERget(0) >= 900 then
        be:FLGset(416, 0)
        be:FLGset(417, 0)
        be:FLGset(418, 0)
        be:FLGset(419, 0)
        be:FLGset(420, 0)
        -- Quest done on very hard; start.lua copies this to flag 930.
        be:FLGset(440, 1)
        be:SYSctlBit("ADD", 0, 2000)
        be:SYSctlBit("ADD", 1, 2000)
        be:SYSctlBit("ADD", 2, 2000)
        be:SYSctlBit("ADD", 3, 2000)
        be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
        funcOpenMessage("mess")
        funcOneMessage(mswk25128)
        funcCloseMessage("mess", "n_digilfm", "デジルフ", 1)
        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
        be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
        be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
    elseif be:COUNTERget(0) > 600 then
        be:FLGset(416, 0)
        be:FLGset(417, 0)
        be:FLGset(418, 0)
        be:FLGset(419, 0)
        be:FLGset(420, 0)
        be:FLGset(440, 1)
        be:SYSctlBit("ADD", 0, 5000)
        be:SYSctlBit("ADD", 1, 5000)
        be:SYSctlBit("ADD", 2, 5000)
        be:SYSctlBit("ADD", 3, 5000)
        be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
        funcOpenMessage("mess")
        funcOneMessage(mswk25129)
        funcCloseMessage("mess", "n_digilfm", "デジルフ", 1)
        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
        be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
        be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
    elseif be:COUNTERget(0) == 600 then
        -- Flag 512: the weapon for exactly 600 on very hard has already been given.
        if be:FLGisOn(512) == 0 then
            if be:SYSctlDeviceFolder("ISMAX", 0, 0, 0, 0, 0) == 1 then
                g_IFLG08 = 0
                if be:SYSgetPlayerNinzu() == 1 then
                    funcOpenMessage("talk", "n_digilfm", "デジルフ", 1)
                    funcOneMessage(mswk25092)
                    funcOneMessage(mswk25093)
                    funcCloseMessage("talk", "n_digilfm", "デジルフ", 1)
                    be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                    be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                    be:FLGset(409, 1)
                    be:FLGset(376, 1)
                    be:FLGset(384, 1)
                    be:FLGset(571, 1)
                    be:FLGset(415, 0)
                    be:FLGset(424, 1)
                    be:sd("MODELCTRL", "g_cytrerp2", 0, "SQ_POWEROF")
                elseif be:SYSgetPlayerNinzu() >= 2 then
                    funcOpenMessage("talk", "n_digilfm", "デジルフ", 1)
                    funcOneMessage(mswk25146)
                    funcOneMessage(mswk25147)
                    funcCloseMessage("talk", "n_digilfm", "デジルフ", 1)
                    be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                    be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                    be:FLGset(409, 1)
                    be:FLGset(376, 1)
                    be:FLGset(384, 1)
                    be:FLGset(571, 1)
                    be:FLGset(415, 0)
                    be:FLGset(424, 1)
                    be:sd("MODELCTRL", "g_cytrerp2", 0, "SQ_POWEROF")
                end
            elseif be:SYSctlDeviceFolder("ISMAX", 0, 0, 0, 0, 0) == 0 then
                be:FLGset(416, 0)
                be:FLGset(417, 0)
                be:FLGset(418, 0)
                be:FLGset(419, 0)
                be:FLGset(420, 0)
                be:FLGset(512, 1)
                be:FLGset(440, 1)
                if be:SYSgetPlayerNinzu() == 1 then
                    if be:SYSgetPlayerName(0) == "p_agumon" or be:SYSgetPlayerName(0) == "p_hekabut" or be:SYSgetPlayerName(0) == "p_susanoo" then
                        -- The best weapon of the group on very hard: revision 128, 2 sockets.
                        be:SYSctlDeviceFolder("SET", 0, "weapon", 19, 128, 2)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                        funcOpenMessage("mess")
                        funcOneMessage(mswk25374)
                        funcCloseMessage("mess", "n_digilfm", "デジルフ", 1)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
                    elseif be:SYSgetPlayerName(0) == "p_vmon" or be:SYSgetPlayerName(0) == "p_weregaru" or be:SYSgetPlayerName(0) == "p_impdrapm" then
                        be:SYSctlDeviceFolder("SET", 0, "weapon", 44, 128, 2)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                        funcOpenMessage("mess")
                        funcOneMessage(mswk25375)
                        funcCloseMessage("mess", "n_digilfm", "デジルフ", 1)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
                    elseif be:SYSgetPlayerName(0) == "p_girumon" or be:SYSgetPlayerName(0) == "p_angelr" or be:SYSgetPlayerName(0) == "p_dukecrim" then
                        be:SYSctlDeviceFolder("SET", 0, "weapon", 69, 128, 2)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                        funcOpenMessage("mess")
                        funcOneMessage(mswk25376)
                        funcCloseMessage("mess", "n_digilfm", "デジルフ", 1)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
                    elseif be:SYSgetPlayerName(0) == "p_dorumon" or be:SYSgetPlayerName(0) == "p_alpha" then
                        be:SYSctlDeviceFolder("SET", 0, "weapon", 94, 128, 2)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                        funcOpenMessage("mess")
                        funcOneMessage(mswk25377)
                        funcCloseMessage("mess", "n_digilfm", "デジルフ", 1)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
                    elseif be:SYSgetPlayerName(0) == "p_beelzeb" or be:SYSgetPlayerName(0) == "p_impdrafm" or be:SYSgetPlayerName(0) == "p_metalgaru" then
                        be:SYSctlDeviceFolder("SET", 0, "weapon", 215, 128, 2)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                        funcOpenMessage("mess")
                        funcOneMessage(mswk25378)
                        funcCloseMessage("mess", "n_digilfm", "デジルフ", 1)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
                    elseif be:SYSgetPlayerName(0) == "p_wargrey" or be:SYSgetPlayerName(0) == "p_bwargrey" then
                        be:SYSctlDeviceFolder("SET", 0, "weapon", 190, 128, 2)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                        funcOpenMessage("mess")
                        funcOneMessage(mswk25379)
                        funcCloseMessage("mess", "n_digilfm", "デジルフ", 1)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
                    end
                elseif be:SYSgetPlayerNinzu() >= 2 then
                    if be:SYSgetPlayerName(0) == "p_agumon" or be:SYSgetPlayerName(0) == "p_hekabut" or be:SYSgetPlayerName(0) == "p_susanoo" then
                        be:SYSctlDeviceFolder("SET", 0, "weapon", 19, 128, 2)
                        be:SYSctlBit("ADD", 1, 20000)
                        be:SYSctlBit("ADD", 2, 20000)
                        be:SYSctlBit("ADD", 3, 20000)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                        funcOpenMessage("mess")
                        funcOneMessage(mswk25380)
                        funcOneMessage(mswk25133)
                        funcCloseMessage("mess", "n_digilfm", "デジルフ", 1)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
                    elseif be:SYSgetPlayerName(0) == "p_vmon" or be:SYSgetPlayerName(0) == "p_weregaru" or be:SYSgetPlayerName(0) == "p_impdrapm" then
                        be:SYSctlDeviceFolder("SET", 0, "weapon", 44, 128, 2)
                        be:SYSctlBit("ADD", 1, 20000)
                        be:SYSctlBit("ADD", 2, 20000)
                        be:SYSctlBit("ADD", 3, 20000)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                        funcOpenMessage("mess")
                        funcOneMessage(mswk25381)
                        funcOneMessage(mswk25133)
                        funcCloseMessage("mess", "n_digilfm", "デジルフ", 1)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
                    elseif be:SYSgetPlayerName(0) == "p_girumon" or be:SYSgetPlayerName(0) == "p_angelr" or be:SYSgetPlayerName(0) == "p_dukecrim" then
                        be:SYSctlDeviceFolder("SET", 0, "weapon", 69, 128, 2)
                        be:SYSctlBit("ADD", 1, 20000)
                        be:SYSctlBit("ADD", 2, 20000)
                        be:SYSctlBit("ADD", 3, 20000)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                        funcOpenMessage("mess")
                        funcOneMessage(mswk25382)
                        funcOneMessage(mswk25133)
                        funcCloseMessage("mess", "n_digilfm", "デジルフ", 1)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
                    elseif be:SYSgetPlayerName(0) == "p_dorumon" or be:SYSgetPlayerName(0) == "p_alpha" then
                        be:SYSctlDeviceFolder("SET", 0, "weapon", 94, 128, 2)
                        be:SYSctlBit("ADD", 1, 20000)
                        be:SYSctlBit("ADD", 2, 20000)
                        be:SYSctlBit("ADD", 3, 20000)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                        funcOpenMessage("mess")
                        funcOneMessage(mswk25383)
                        funcOneMessage(mswk25133)
                        funcCloseMessage("mess", "n_digilfm", "デジルフ", 1)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
                    elseif be:SYSgetPlayerName(0) == "p_beelzeb" or be:SYSgetPlayerName(0) == "p_impdrafm" or be:SYSgetPlayerName(0) == "p_metalgaru" then
                        be:SYSctlDeviceFolder("SET", 0, "weapon", 215, 128, 2)
                        be:SYSctlBit("ADD", 1, 20000)
                        be:SYSctlBit("ADD", 2, 20000)
                        be:SYSctlBit("ADD", 3, 20000)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                        funcOpenMessage("mess")
                        funcOneMessage(mswk25384)
                        funcOneMessage(mswk25133)
                        funcCloseMessage("mess", "n_digilfm", "デジルフ", 1)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
                    elseif be:SYSgetPlayerName(0) == "p_wargrey" or be:SYSgetPlayerName(0) == "p_bwargrey" then
                        be:SYSctlDeviceFolder("SET", 0, "weapon", 190, 128, 2)
                        be:SYSctlBit("ADD", 1, 20000)
                        be:SYSctlBit("ADD", 2, 20000)
                        be:SYSctlBit("ADD", 3, 20000)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                        funcOpenMessage("mess")
                        funcOneMessage(mswk25385)
                        funcOneMessage(mswk25133)
                        funcCloseMessage("mess", "n_digilfm", "デジルフ", 1)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
                    end
                end
            end
        elseif be:FLGisOn(512) == 1 then
            be:SYSctlBit("ADD", 0, 20000)
            be:SYSctlBit("ADD", 1, 20000)
            be:SYSctlBit("ADD", 2, 20000)
            be:SYSctlBit("ADD", 3, 20000)
            be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
            funcOpenMessage("mess")
            funcOneMessage(mswk25131)
            funcCloseMessage("mess", "n_digilfm", "デジルフ", 1)
            be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
            be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
            be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
            be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
        end
    elseif be:COUNTERget(0) >= 0 then
        if be:FLGisOn(513) == 0 then
            if be:SYSctlDeviceFolder("ISMAX", 0, 0, 0, 0, 0) == 1 then
                g_IFLG08 = 0
                if be:SYSgetPlayerNinzu() == 1 then
                    funcOpenMessage("talk", "n_digilfm", "デジルフ", 1)
                    funcOneMessage(mswk25092)
                    funcOneMessage(mswk25093)
                    funcCloseMessage("talk", "n_digilfm", "デジルフ", 1)
                    be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                    be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                    be:FLGset(409, 1)
                    be:FLGset(376, 1)
                    be:FLGset(384, 1)
                    be:FLGset(571, 1)
                    be:FLGset(415, 0)
                    be:FLGset(424, 1)
                    be:sd("MODELCTRL", "g_cytrerp2", 0, "SQ_POWEROF")
                elseif be:SYSgetPlayerNinzu() >= 2 then
                    funcOpenMessage("talk", "n_digilfm", "デジルフ", 1)
                    funcOneMessage(mswk25146)
                    funcOneMessage(mswk25147)
                    funcCloseMessage("talk", "n_digilfm", "デジルフ", 1)
                    be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                    be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                    be:FLGset(409, 1)
                    be:FLGset(376, 1)
                    be:FLGset(384, 1)
                    be:FLGset(571, 1)
                    be:FLGset(415, 0)
                    be:FLGset(424, 1)
                    be:sd("MODELCTRL", "g_cytrerp2", 0, "SQ_POWEROF")
                end
            elseif be:SYSctlDeviceFolder("ISMAX", 0, 0, 0, 0, 0) == 0 then
                be:FLGset(416, 0)
                be:FLGset(417, 0)
                be:FLGset(418, 0)
                be:FLGset(419, 0)
                be:FLGset(420, 0)
                be:FLGset(513, 1)
                be:FLGset(440, 1)
                if be:SYSgetPlayerNinzu() == 1 then
                    if be:SYSgetPlayerName(0) == "p_agumon" or be:SYSgetPlayerName(0) == "p_hekabut" or be:SYSgetPlayerName(0) == "p_susanoo" then
                        be:SYSctlDeviceFolder("SET", 0, "weapon", 15, 32, 4)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                        funcOpenMessage("mess")
                        funcOneMessage(mswk25134)
                        funcCloseMessage("mess", "n_digilfm", "デジルフ", 1)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
                    elseif be:SYSgetPlayerName(0) == "p_vmon" or be:SYSgetPlayerName(0) == "p_weregaru" or be:SYSgetPlayerName(0) == "p_impdrapm" then
                        be:SYSctlDeviceFolder("SET", 0, "weapon", 40, 32, 4)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                        funcOpenMessage("mess")
                        funcOneMessage(mswk25135)
                        funcCloseMessage("mess", "n_digilfm", "デジルフ", 1)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
                    elseif be:SYSgetPlayerName(0) == "p_girumon" or be:SYSgetPlayerName(0) == "p_angelr" or be:SYSgetPlayerName(0) == "p_dukecrim" then
                        be:SYSctlDeviceFolder("SET", 0, "weapon", 65, 32, 4)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                        funcOpenMessage("mess")
                        funcOneMessage(mswk25136)
                        funcCloseMessage("mess", "n_digilfm", "デジルフ", 1)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
                    elseif be:SYSgetPlayerName(0) == "p_dorumon" or be:SYSgetPlayerName(0) == "p_alpha" then
                        be:SYSctlDeviceFolder("SET", 0, "weapon", 90, 32, 4)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                        funcOpenMessage("mess")
                        funcOneMessage(mswk25137)
                        funcCloseMessage("mess", "n_digilfm", "デジルフ", 1)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
                    elseif be:SYSgetPlayerName(0) == "p_beelzeb" or be:SYSgetPlayerName(0) == "p_impdrafm" or be:SYSgetPlayerName(0) == "p_metalgaru" then
                        be:SYSctlDeviceFolder("SET", 0, "weapon", 209, 32, 4)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                        funcOpenMessage("mess")
                        funcOneMessage(mswk25138)
                        funcCloseMessage("mess", "n_digilfm", "デジルフ", 1)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
                    elseif be:SYSgetPlayerName(0) == "p_wargrey" or be:SYSgetPlayerName(0) == "p_bwargrey" then
                        be:SYSctlDeviceFolder("SET", 0, "weapon", 184, 32, 4)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                        funcOpenMessage("mess")
                        funcOneMessage(mswk25139)
                        funcCloseMessage("mess", "n_digilfm", "デジルフ", 1)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
                    end
                elseif be:SYSgetPlayerNinzu() >= 2 then
                    if be:SYSgetPlayerName(0) == "p_agumon" or be:SYSgetPlayerName(0) == "p_hekabut" or be:SYSgetPlayerName(0) == "p_susanoo" then
                        be:SYSctlDeviceFolder("SET", 0, "weapon", 15, 32, 4)
                        be:SYSctlBit("ADD", 1, 15000)
                        be:SYSctlBit("ADD", 2, 15000)
                        be:SYSctlBit("ADD", 3, 15000)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                        funcOpenMessage("mess")
                        funcOneMessage(mswk25140)
                        funcOneMessage(mswk25132)
                        funcCloseMessage("mess", "n_digilfm", "デジルフ", 1)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
                    elseif be:SYSgetPlayerName(0) == "p_vmon" or be:SYSgetPlayerName(0) == "p_weregaru" or be:SYSgetPlayerName(0) == "p_impdrapm" then
                        be:SYSctlDeviceFolder("SET", 0, "weapon", 40, 32, 4)
                        be:SYSctlBit("ADD", 1, 15000)
                        be:SYSctlBit("ADD", 2, 15000)
                        be:SYSctlBit("ADD", 3, 15000)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                        funcOpenMessage("mess")
                        funcOneMessage(mswk25141)
                        funcOneMessage(mswk25132)
                        funcCloseMessage("mess", "n_digilfm", "デジルフ", 1)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
                    elseif be:SYSgetPlayerName(0) == "p_girumon" or be:SYSgetPlayerName(0) == "p_angelr" or be:SYSgetPlayerName(0) == "p_dukecrim" then
                        be:SYSctlDeviceFolder("SET", 0, "weapon", 65, 32, 4)
                        be:SYSctlBit("ADD", 1, 15000)
                        be:SYSctlBit("ADD", 2, 15000)
                        be:SYSctlBit("ADD", 3, 15000)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                        funcOpenMessage("mess")
                        funcOneMessage(mswk25142)
                        funcOneMessage(mswk25132)
                        funcCloseMessage("mess", "n_digilfm", "デジルフ", 1)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
                    elseif be:SYSgetPlayerName(0) == "p_dorumon" or be:SYSgetPlayerName(0) == "p_alpha" then
                        be:SYSctlDeviceFolder("SET", 0, "weapon", 90, 32, 4)
                        be:SYSctlBit("ADD", 1, 15000)
                        be:SYSctlBit("ADD", 2, 15000)
                        be:SYSctlBit("ADD", 3, 15000)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                        funcOpenMessage("mess")
                        funcOneMessage(mswk25143)
                        funcOneMessage(mswk25132)
                        funcCloseMessage("mess", "n_digilfm", "デジルフ", 1)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
                    elseif be:SYSgetPlayerName(0) == "p_beelzeb" or be:SYSgetPlayerName(0) == "p_impdrafm" or be:SYSgetPlayerName(0) == "p_metalgaru" then
                        be:SYSctlDeviceFolder("SET", 0, "weapon", 209, 32, 4)
                        be:SYSctlBit("ADD", 1, 15000)
                        be:SYSctlBit("ADD", 2, 15000)
                        be:SYSctlBit("ADD", 3, 15000)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                        funcOpenMessage("mess")
                        funcOneMessage(mswk25144)
                        funcOneMessage(mswk25132)
                        funcCloseMessage("mess", "n_digilfm", "デジルフ", 1)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
                    elseif be:SYSgetPlayerName(0) == "p_wargrey" or be:SYSgetPlayerName(0) == "p_bwargrey" then
                        be:SYSctlDeviceFolder("SET", 0, "weapon", 184, 32, 4)
                        be:SYSctlBit("ADD", 1, 15000)
                        be:SYSctlBit("ADD", 2, 15000)
                        be:SYSctlBit("ADD", 3, 15000)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
                        funcOpenMessage("mess")
                        funcOneMessage(mswk25145)
                        funcOneMessage(mswk25132)
                        funcCloseMessage("mess", "n_digilfm", "デジルフ", 1)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
                        be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
                        be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
                    end
                end
            end
        elseif be:FLGisOn(513) == 1 then
            be:SYSctlBit("ADD", 0, 15000)
            be:SYSctlBit("ADD", 1, 15000)
            be:SYSctlBit("ADD", 2, 15000)
            be:SYSctlBit("ADD", 3, 15000)
            be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT", 5)
            funcOpenMessage("mess")
            funcOneMessage(mswk25130)
            funcCloseMessage("mess", "n_digilfm", "デジルフ", 1)
            be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
            be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
            be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_LOBBY", 180)
            be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_LOBBY", 180)
        end
    end
end
be:DMrun()
