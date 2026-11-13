// generated from rosidl_generator_c/resource/idl__functions.c.em
// with input from rm_decision_interfaces:msg/Attitude.idl
// generated code does not contain a copyright notice
#include "rm_decision_interfaces/msg/detail/attitude__functions.h"

#include <assert.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "rcutils/allocator.h"


// Include directives for member types
// Member `attitude_name`
#include "rosidl_runtime_c/string_functions.h"

bool
rm_decision_interfaces__msg__Attitude__init(rm_decision_interfaces__msg__Attitude * msg)
{
  if (!msg) {
    return false;
  }
  // attitude_type
  // attitude_name
  if (!rosidl_runtime_c__String__init(&msg->attitude_name)) {
    rm_decision_interfaces__msg__Attitude__fini(msg);
    return false;
  }
  // timestamp
  return true;
}

void
rm_decision_interfaces__msg__Attitude__fini(rm_decision_interfaces__msg__Attitude * msg)
{
  if (!msg) {
    return;
  }
  // attitude_type
  // attitude_name
  rosidl_runtime_c__String__fini(&msg->attitude_name);
  // timestamp
}

bool
rm_decision_interfaces__msg__Attitude__are_equal(const rm_decision_interfaces__msg__Attitude * lhs, const rm_decision_interfaces__msg__Attitude * rhs)
{
  if (!lhs || !rhs) {
    return false;
  }
  // attitude_type
  if (lhs->attitude_type != rhs->attitude_type) {
    return false;
  }
  // attitude_name
  if (!rosidl_runtime_c__String__are_equal(
      &(lhs->attitude_name), &(rhs->attitude_name)))
  {
    return false;
  }
  // timestamp
  if (lhs->timestamp != rhs->timestamp) {
    return false;
  }
  return true;
}

bool
rm_decision_interfaces__msg__Attitude__copy(
  const rm_decision_interfaces__msg__Attitude * input,
  rm_decision_interfaces__msg__Attitude * output)
{
  if (!input || !output) {
    return false;
  }
  // attitude_type
  output->attitude_type = input->attitude_type;
  // attitude_name
  if (!rosidl_runtime_c__String__copy(
      &(input->attitude_name), &(output->attitude_name)))
  {
    return false;
  }
  // timestamp
  output->timestamp = input->timestamp;
  return true;
}

rm_decision_interfaces__msg__Attitude *
rm_decision_interfaces__msg__Attitude__create()
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  rm_decision_interfaces__msg__Attitude * msg = (rm_decision_interfaces__msg__Attitude *)allocator.allocate(sizeof(rm_decision_interfaces__msg__Attitude), allocator.state);
  if (!msg) {
    return NULL;
  }
  memset(msg, 0, sizeof(rm_decision_interfaces__msg__Attitude));
  bool success = rm_decision_interfaces__msg__Attitude__init(msg);
  if (!success) {
    allocator.deallocate(msg, allocator.state);
    return NULL;
  }
  return msg;
}

void
rm_decision_interfaces__msg__Attitude__destroy(rm_decision_interfaces__msg__Attitude * msg)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (msg) {
    rm_decision_interfaces__msg__Attitude__fini(msg);
  }
  allocator.deallocate(msg, allocator.state);
}


bool
rm_decision_interfaces__msg__Attitude__Sequence__init(rm_decision_interfaces__msg__Attitude__Sequence * array, size_t size)
{
  if (!array) {
    return false;
  }
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  rm_decision_interfaces__msg__Attitude * data = NULL;

  if (size) {
    data = (rm_decision_interfaces__msg__Attitude *)allocator.zero_allocate(size, sizeof(rm_decision_interfaces__msg__Attitude), allocator.state);
    if (!data) {
      return false;
    }
    // initialize all array elements
    size_t i;
    for (i = 0; i < size; ++i) {
      bool success = rm_decision_interfaces__msg__Attitude__init(&data[i]);
      if (!success) {
        break;
      }
    }
    if (i < size) {
      // if initialization failed finalize the already initialized array elements
      for (; i > 0; --i) {
        rm_decision_interfaces__msg__Attitude__fini(&data[i - 1]);
      }
      allocator.deallocate(data, allocator.state);
      return false;
    }
  }
  array->data = data;
  array->size = size;
  array->capacity = size;
  return true;
}

void
rm_decision_interfaces__msg__Attitude__Sequence__fini(rm_decision_interfaces__msg__Attitude__Sequence * array)
{
  if (!array) {
    return;
  }
  rcutils_allocator_t allocator = rcutils_get_default_allocator();

  if (array->data) {
    // ensure that data and capacity values are consistent
    assert(array->capacity > 0);
    // finalize all array elements
    for (size_t i = 0; i < array->capacity; ++i) {
      rm_decision_interfaces__msg__Attitude__fini(&array->data[i]);
    }
    allocator.deallocate(array->data, allocator.state);
    array->data = NULL;
    array->size = 0;
    array->capacity = 0;
  } else {
    // ensure that data, size, and capacity values are consistent
    assert(0 == array->size);
    assert(0 == array->capacity);
  }
}

rm_decision_interfaces__msg__Attitude__Sequence *
rm_decision_interfaces__msg__Attitude__Sequence__create(size_t size)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  rm_decision_interfaces__msg__Attitude__Sequence * array = (rm_decision_interfaces__msg__Attitude__Sequence *)allocator.allocate(sizeof(rm_decision_interfaces__msg__Attitude__Sequence), allocator.state);
  if (!array) {
    return NULL;
  }
  bool success = rm_decision_interfaces__msg__Attitude__Sequence__init(array, size);
  if (!success) {
    allocator.deallocate(array, allocator.state);
    return NULL;
  }
  return array;
}

void
rm_decision_interfaces__msg__Attitude__Sequence__destroy(rm_decision_interfaces__msg__Attitude__Sequence * array)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (array) {
    rm_decision_interfaces__msg__Attitude__Sequence__fini(array);
  }
  allocator.deallocate(array, allocator.state);
}

bool
rm_decision_interfaces__msg__Attitude__Sequence__are_equal(const rm_decision_interfaces__msg__Attitude__Sequence * lhs, const rm_decision_interfaces__msg__Attitude__Sequence * rhs)
{
  if (!lhs || !rhs) {
    return false;
  }
  if (lhs->size != rhs->size) {
    return false;
  }
  for (size_t i = 0; i < lhs->size; ++i) {
    if (!rm_decision_interfaces__msg__Attitude__are_equal(&(lhs->data[i]), &(rhs->data[i]))) {
      return false;
    }
  }
  return true;
}

bool
rm_decision_interfaces__msg__Attitude__Sequence__copy(
  const rm_decision_interfaces__msg__Attitude__Sequence * input,
  rm_decision_interfaces__msg__Attitude__Sequence * output)
{
  if (!input || !output) {
    return false;
  }
  if (output->capacity < input->size) {
    const size_t allocation_size =
      input->size * sizeof(rm_decision_interfaces__msg__Attitude);
    rcutils_allocator_t allocator = rcutils_get_default_allocator();
    rm_decision_interfaces__msg__Attitude * data =
      (rm_decision_interfaces__msg__Attitude *)allocator.reallocate(
      output->data, allocation_size, allocator.state);
    if (!data) {
      return false;
    }
    // If reallocation succeeded, memory may or may not have been moved
    // to fulfill the allocation request, invalidating output->data.
    output->data = data;
    for (size_t i = output->capacity; i < input->size; ++i) {
      if (!rm_decision_interfaces__msg__Attitude__init(&output->data[i])) {
        // If initialization of any new item fails, roll back
        // all previously initialized items. Existing items
        // in output are to be left unmodified.
        for (; i-- > output->capacity; ) {
          rm_decision_interfaces__msg__Attitude__fini(&output->data[i]);
        }
        return false;
      }
    }
    output->capacity = input->size;
  }
  output->size = input->size;
  for (size_t i = 0; i < input->size; ++i) {
    if (!rm_decision_interfaces__msg__Attitude__copy(
        &(input->data[i]), &(output->data[i])))
    {
      return false;
    }
  }
  return true;
}
