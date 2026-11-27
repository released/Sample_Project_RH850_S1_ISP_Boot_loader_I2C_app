/* Project/API reading notes: One selected device update interface.
 * Baud/address/protocol values must match the board backend, paired Boot/App image contract and
 * Tool selection.
 * The independent diagnostic Log UART is not the binary ISP data channel.
 */
#ifndef ISP_TRANSPORT_CONFIG_H
#define ISP_TRANSPORT_CONFIG_H
/* EVM data pins are separate from RLIN30 diagnostic text.
 * IRQ indexes are channels, not RL78 vector byte addresses.
 */
#define ISP_CONTRACT_ID (2U)
#define ISP_UPDATE_TRANSPORT (2U)
#define ISP_BOOT_PROTOCOL_ID (0x49U)
#define ISP_BOOT_PROTOCOL_VERSION (1U)
#define ISP_BUS_RATE (100000UL)
#define ISP_POLICY_UART_BAUD (0UL)
#define ISP_LINK_PARAMETER_0 (100000UL)
#define ISP_LINK_PARAMETER_1 (0x20UL)
#define ISP_I2C_ADDRESS (0x20U)
#define ISP_INTERBYTE_TIMEOUT_MS (200U)
#define ISP_BOOT_IDLE_TIMEOUT_MS (30000U)
#endif