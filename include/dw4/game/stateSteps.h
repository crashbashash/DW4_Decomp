#ifndef DW4_GAME_STATESTEPS_H
#define DW4_GAME_STATESTEPS_H

/* The game's state machines count in four fields: _st0 is the state, _st1 the step inside it and _st2 and _st3 count
 * inside that step. Moving on at one level starts the levels below it again. */

template <class T> static inline void setState(T *machine, int state) {
    machine->_st0 = state;
    machine->_st1 = machine->_st2 = machine->_st3 = 0;
}

template <class T> static inline void nextState(T *machine) {
    machine->_st0++;
    machine->_st1 = machine->_st2 = machine->_st3 = 0;
}

template <class T> static inline void setStep(T *machine, int step) {
    machine->_st1 = step;
    machine->_st2 = machine->_st3 = 0;
}

template <class T> static inline void nextStep(T *machine) {
    machine->_st1++;
    machine->_st2 = machine->_st3 = 0;
}

template <class T> static inline void setSubStep(T *machine, int subStep) {
    machine->_st2 = subStep;
    machine->_st3 = 0;
}

template <class T> static inline void nextSubStep(T *machine) {
    machine->_st2++;
    machine->_st3 = 0;
}

/* The same for the four counts of a player's memory-card work, _sysStat0 to _sysStat3. */
template <class T> static inline void setStage(T *work, int stage) {
    work->_sysStat0 = stage;
    work->_sysStat1 = work->_sysStat2 = work->_sysStat3 = 0;
}

template <class T> static inline void setStageStep(T *work, int step) {
    work->_sysStat1 = step;
    work->_sysStat2 = work->_sysStat3 = 0;
}

template <class T> static inline void nextStageStep(T *work) {
    work->_sysStat1++;
    work->_sysStat2 = work->_sysStat3 = 0;
}

template <class T> static inline void setStageSubStep(T *work, int subStep) {
    work->_sysStat2 = subStep;
    work->_sysStat3 = 0;
}

template <class T> static inline void nextStageSubStep(T *work) {
    work->_sysStat2++;
    work->_sysStat3 = 0;
}

#endif
