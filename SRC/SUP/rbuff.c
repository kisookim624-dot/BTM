/*
 * rbuff.c
 *
 *  Created on: Nov 21, 2022
 *      Author: JW.K
 */
/************************************************ Include Start ***********************************************/
#include "rbuff.h"
/************************************************ Variable Start ***********************************************/
rbuf_t dec_rs422_rbuf;
rbuf_t spare_rs422_rbuf;
rbuf_t spi_rbuf;

/************************************************ Ring Buffer Control Logic Start ***********************************************/
/*---------------------------------------------------------------------------
|  FUNCTIONS  : rbuf_put
|  BRIEF      : Ring-Buffer Put Function
|  PARAMETERS : *rbuf, *data, sz_data
|  RETURNS    : None
+----------------------------------------------------------------------------*/
void rbuf_put( rbuf_t *rbuf, uint8_t *data, int sz_data)
{

  if ( MAX_RBUF_DATA_SIZE < sz_data)    sz_data = MAX_RBUF_DATA_SIZE;

  rbuf->item[rbuf->rb_head].sz_data = sz_data;
  memcpy( rbuf->item[rbuf->rb_head].data, data, sizeof( rbuf->item[rbuf->rb_head].data));

  rbuf->rb_head = ( rbuf->rb_head +1) % MAX_RBUF_SIZE;
  if ( rbuf->rb_head == rbuf->rb_tail){
    rbuf->rb_tail = ( rbuf->rb_tail +1) % MAX_RBUF_SIZE;
  }
}
/*---------------------------------------------------------------------------
|  FUNCTIONS  : rbuf_get
|  BRIEF      : Ring-Buffer Get Function
|  PARAMETERS : *rbuf, *data, sz_data
|  RETURNS    : None
+----------------------------------------------------------------------------*/
int rbuf_get( rbuf_t *rbuf, uint8_t *buf, int sz_buf)
{

  if ( rbuf->rb_head == rbuf->rb_tail){
    return 0;
  }

  memset( buf, 0, sz_buf);
  int sz_data = rbuf->item[rbuf->rb_tail].sz_data;
  if ( sz_buf < sz_data)   sz_data= sz_buf;
  memcpy( buf, rbuf->item[rbuf->rb_tail].data, sz_data);

  rbuf->rb_tail = ( rbuf->rb_tail +1) % MAX_RBUF_SIZE;

  return sz_data;
}
/*---------------------------------------------------------------------------
|  FUNCTIONS  : rbuf_isin
|  BRIEF      : Ring-Buffer Isin Function
|  PARAMETERS : *rbuf
|  RETURNS    : None
+----------------------------------------------------------------------------*/
int rbuf_isin(rbuf_t *rbuf)
{

   return rbuf->rb_head != rbuf->rb_tail;
}
/*---------------------------------------------------------------------------
|  FUNCTIONS  : rbuf_init
|  BRIEF      : Ring-Buffer Init Function
|  PARAMETERS : *rbuf
|  RETURNS    : None
+----------------------------------------------------------------------------*/
void rbuf_init( rbuf_t *rbuf)
{
  rbuf->rb_head = rbuf->rb_tail = 0;
}
