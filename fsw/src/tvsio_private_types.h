/*=======================================================================================
** File Name:  tvsio_private_types.h
**
** Title:  Type Header File for TVSIO Application
**
** $Author:    Nexsys
** $Revision: 1.1 $
** $Date:      2018-03-08
**
** Purpose:  This header file contains declarations and definitions of all TVSIO's private
**           data structures and data types.
**
** Modification History:
**   Date | Author | Description
**   ---------------------------
**   2018-03-08 | Nexsys | Build #: Code Started
**
**=====================================================================================*/
    
#ifndef _TVSIO_PRIVATE_TYPES_H_
#define _TVSIO_PRIVATE_TYPES_H_

/*
** Pragmas
*/

/*
** Include Files
*/
#include <stdint.h>
#include <netinet/in.h>

#include "cfe.h"
#include "tvsio_platform_cfg.h"

/*
** Local Defines
*/

typedef void (*TVS_PackStructFunction)(void **buffer, void *mystruct);
typedef uint32_t (*TVS_UnpackStructFunction)(void *mystruct, void *buffer);

//-----------------------------------------------------------------------------
// MACROS USED TO IMPLEMENT QUEUES FOR LATENCY DATA IN A MAPPING
#define TVSQ_DECLARE(q,type, size) static const int q##_SIZE = size;\
                        long long q##_TIMES[size];\
                        type q[size];
                         
#define TVSQ_INIT(q)      (q)->front = (q)->back = 0
#define TVSQ_ISEMPTY(q)   ((q)->front==(q)->back)
#define TVSQ_FRONT(q)     (q)->elem_ptr = &((q)->queue_ptr[(q)->front*(q)->elemSize]);\
                          (q)->elemTime = (q)->times_ptr[(q)->front]
#define TVSQ_POP(q)       (q)->front = ((q)->front + 1) % ((q)->queueSize)
#define TVSQ_PUSH(q, data, tgtTime) memcpy(&((q)->queue_ptr[(q)->back*(q)->elemSize]), (data), (q)->elemSize);\
                            (q)->times_ptr[(q)->back] = (tgtTime);\
                            (q)->back = ((q)->back + 1) % ((q)->queueSize)
//-----------------------------------------------------------------------------

/*
** Local Structure Declarations
*/

enum FlowDirection { TrickToCfs = 1, CfsToTrick = 2, BiDirectional = 3 };

typedef struct 
{
    uint8 * queue_ptr;
    long long * times_ptr;
    int elemSize;
    int front;
    int back;
    int queueSize;
    uint8 * elem_ptr;
    long long elemTime;
} TVSIO_LatencyQueue;


typedef struct
{
    int32 memberCount;
    const char **validateMessages; // will be NULL for command types
    const char **initMessages; // will be NULL for command types

    uint8 packetType; // 0 for tlm, 1 for cmd
    uint32 commandCode;

    uint8 connectionIndex;
    uint8 flowDirection;
    uint32 msgId;
    int32 unpackedSize;

    double trickToCfsRate;
    long long trickToCfsRateInTics;
    long long nextSendTic;

    double transmitLatency;
    long long latencyInTics;

    // TODO: make sure these are initialized on the heap in your generated code
    char *unpackedDataBuffer; // include header (filled out on init) for performance reasons in this buffer...
    char **packedCommandBuffer;

    TVS_PackStructFunction pack;
    TVS_UnpackStructFunction unpack;

    TVSIO_LatencyQueue latencyQueue;
    
} TVSIO_Mapping;

typedef struct
{
    CFE_MSG_CommandHeader_t ucCmdHeader;
} TVSIO_NoArgCmd_t;

typedef struct
{
    uint32  counter;

    /* TODO:  Add input data to this application here, such as raw data read from I/O
    **        devices or data subscribed from other apps' output data.
    */

} TVSIO_InData_t;

typedef struct
{
    CFE_MSG_TelemetryHeader_t ucTlmHeader;
    uint32  uiCounter;
} TVSIO_OutData_t;

typedef struct
{
    int32 socket;
    struct sockaddr_in serv_addr;
    long long trickToCfsRateInTics;
    long long nextTimeToRunInTics;
    int64 nextConnPrintTimeInSecs;
    int64 nextConnRetryInSecs;
    char buffer[8192];
} TVSIO_TrickServer_t;

typedef struct
{
    char frameBuffer[TVSIO_FRAME_DATA_BUFFER_SIZE];
    uint32 frameBufferLength;
} TVSIO_FrameDataBuffer_t;

/* TODO:  Add more private structure definitions here, if necessary. */

/*
** External Global Variables
*/

/*
** Global Variables
*/

/*
** Local Variables
*/

/*
** Local Function Prototypes
*/

#endif /* _TVSIO_PRIVATE_TYPES_H_ */

/*=======================================================================================
** End of file tvsio_private_types.h
**=====================================================================================*/
    
