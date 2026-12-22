-- n_recorder_00.lua
-- Talk of the first recorder (n_recorder, copy 0): opens the message window, shows four pages one after the other and
-- closes it. It depends on no story flag.
if 1 == 1 then
    if 1 == 1 then
        funcOpenMessage("mess", "n_recorder")
        mswk11432 = "TALKFONT01/font00/I<31>"
        funcOneMessage(mswk11432)
        mswk11433 = "TALKFONT01/font00/I<32>"
        funcOneMessage(mswk11433)
        mswk11434 = "TALKFONT01/font00/I<33>"
        funcOneMessage(mswk11434)
        mswk11435 = "TALKFONT01/font00/I<34>"
        funcOneMessage(mswk11435)
        funcCloseMessage("mess", "n_recorder")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
end
