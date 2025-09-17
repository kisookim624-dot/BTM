/*
 * rbuff.h
 *
 *  Created on: Nov 21, 2022
 *      Author: JW.K
 */

#ifndef APPLICATION_USER_MLIB_RBUFF_H_
#define APPLICATION_USER_MLIB_RBUFF_H_
/************************************************ Include Start ***********************************************/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "CSIN_TYPE.h"

/************************************************ External Variable Start ***********************************************/
/* Ring_buffer Size Modify 64 -> 32 */
//#define MAX_RBUF_SIZE 64
#define MAX_RBUF_SIZE 32
#define MAX_RBUF_DATA_SIZE 512


typedef struct{
  int sz_data;
  char data[MAX_RBUF_DATA_SIZE];
} rbuf_item_t;

typedef struct{
  int rb_head;
  int rb_tail;
  rbuf_item_t item[MAX_RBUF_SIZE];
} rbuf_t;
extern rbuf_t dec_rs422_rbuf;
extern rbuf_t spare_rs422_rbuf;
extern rbuf_t spi_rbuf;
/************************************************ Global Functions Start ***********************************************/
void rbuf_put(rbuf_t *rbuf, uint8_t *data, int sz_data);
int rbuf_get(rbuf_t *rbuf, uint8_t *buf, int sz_buf);
int rbuf_isin( rbuf_t *rbuf);
void rbuf_init( rbuf_t *rbuf);

#endif /* APPLICATION_USER_MLIB_RBUFF_H_ */
