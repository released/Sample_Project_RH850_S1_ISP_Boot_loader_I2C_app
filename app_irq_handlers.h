#ifndef APP_IRQ_HANDLERS_H
#define APP_IRQ_HANDLERS_H
/* EIINT channel indexes from the RH850/F1KM-S1 interrupt source list.
 * Global EIRET handlers have no channel= pragma; table generation owns routing. */
#define APP_IRQ_HANDLERS(X)                                                                        \
    X(84, r_Config_OSTM0_interrupt)                                                                \
    X(240, IspI2cTxIsr)                                                                            \
    X(241, IspI2cEventIsr)                                                                         \
    X(242, IspI2cRxIsr)                                                                            \
    X(243, IspI2cEndIsr)
#endif