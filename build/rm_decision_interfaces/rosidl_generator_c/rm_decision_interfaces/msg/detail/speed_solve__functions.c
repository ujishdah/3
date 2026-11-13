// generated from rosidl_generator_c/resource/idl__functions.c.em
// with input from rm_decision_interfaces:msg/SpeedSolve.idl
// generated code does not contain a copyright notice
#include "rm_decision_interfaces/msg/detail/speed_solve__functions.h"

#include <assert.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "rcutils/allocator.h"


bool
rm_decision_interfaces__msg__SpeedSolve__init(rm_decision_interfaces__msg__SpeedSolve * msg)
{
  if (!msg) {
    return false;
  }
  // yaw_angle
  // speed_linear_x
  // speed_linear_y
  // speed_angular_z
  return true;
}

void
rm_decision_interfaces__msg__SpeedSolve__fini(rm_decision_interfaces__msg__SpeedSolve * msg)
{
  if (!msg) {
    return;
  }
  // yaw_angle
  // speed_linear_x
  // speed_linear_y
  // speed_angular_z
}

bool
rm_decision_interfaces__msg__SpeedSolve__are_equal(const rm_decision_interfaces__msg__SpeedSolve * lhs, const rm_decision_interfaces__msg__SpeedSolve * rhs)
{
  if (!lhs || !rhs) {
    return false;
  }
  // yaw_angle
  if (lhs->yaw_angle != rhs->yaw_angle) {
    return false;
  }
  // speed_linear_x
  if (lhs->speed_linear_x != rhs->speed_linear_x) {
    return false;
  }
  // speed_linear_y
  if (lhs->speed_linear_y != rhs->speed_linear_y) {
    return false;
  }
  // speed_angular_z
  if (lhs->speed_angular_z != rhs->speed_angular_z) {
    return false;
  }
  return true;
}

bool
rm_decision_interfaces__msg__SpeedSolve__copy(
  const rm_decision_interfaces__msg__SpeedSolve * input,
  rm_decision_interfaces__msg__SpeedSolve * output)
{
  if (!input || !output) {
    return false;
  }
  // yaw_angle
  output->yaw_angle = input->yaw_angle;
  // speed_linear_x
  output->speed_linear_x = input->speed_linear_x;
  // speed_linear_y
  output->speed_linear_y = input->speed_linear_y;
  // speed_angular_z
  output->speed_angular_z = input->speed_angular_z;
  return true;
}

rm_decision_interfaces__msg__SpeedSolve *
rm_decision_interfaces__msg__SpeedSolve__create()
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  rm_decision_interfaces__msg__SpeedSolve * msg = (rm_decision_interfaces__msg__SpeedSolve *)allocator.allocate(sizeof(rm_decision_interfaces__msg__SpeedSolve), allocator.state);
  if (!msg) {
    return NULL;
  }
  memset(msg, 0, sizeof(rm_decision_interfaces__msg__SpeedSolve));
  bool success = rm_decision_interfaces__msg__SpeedSolve__init(msg);
  if (!success) {
    allocator.deallocate(msg, allocator.state);
    return NULL;
  }
  return msg;
}

void
rm_decision_interfaces__msg__SpeedSolve__destroy(rm_decision_interfaces__msg__SpeedSolve * msg)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (msg) {
    rm_decision_interfaces__msg__SpeedSolve__fini(msg);
  }
  allocator.deallocate(msg, allocator.state);
}


bool
rm_decision_interfaces__msg__SpeedSolve__Sequence__init(rm_decision_interfaces__msg__SpeedSolve__Sequence * array, size_t size)
{
  if (!array) {
    return false;
  }
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  rm_decision_interfaces__msg__SpeedSolve * data = NULL;

  if (size) {
    data = (rm_decision_interfaces__msg__SpeedSolve *)allocator.zero_allocate(size, sizeof(rm_decision_interfaces__msg__SpeedSolve), allocator.state);
    if (!data) {
      return false;
    }
    // initialize all array elements
    size_t i;
    for (i = 0; i < size; ++i) {
      bool success = rm_decision_interfaces__msg__SpeedSolve__init(&data[i]);
      if (!success) {
        break;
      }
    }
    if (i < size) {
      // if initialization failed finalize the already initialized array elements
      for (; i > 0; --i) {
        rm_decision_interfaces__msg__SpeedSolve__fini(&data[i - 1]);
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
rm_decision_interfaces__msg__SpeedSolve__Sequence__fini(rm_decision_interfaces__msg__SpeedSolve__Sequence * array)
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
      rm_decision_interfaces__msg__SpeedSolve__fini(&array->data[i]);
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

rm_decision_interfaces__msg__SpeedSolve__Sequence *
rm_decision_interfaces__msg__SpeedSolve__Sequence__create(size_t size)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  rm_decision_interfaces__msg__SpeedSolve__Sequence * array = (rm_decision_interfaces__msg__SpeedSolve__Sequence *)allocator.allocate(sizeof(rm_decision_interfaces__msg__SpeedSolve__Sequence), allocator.state);
  if (!array) {
    return NULL;
  }
  bool success = rm_decision_interfaces__msg__SpeedSolve__Sequence__init(array, size);
  if (!success) {
    allocator.deallocate(array, allocator.state);
    return NULL;
  }
  return array;
}

void
rm_decision_interfaces__msg__SpeedSolve__Sequence__destroy(rm_decision_interfaces__msg__SpeedSolve__Sequence * array)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (array) {
    rm_decision_interfaces__msg__SpeedSolve__Sequence__fini(array);
  }
  allocator.deallocate(array, allocator.state);
}

bool
rm_decision_interfaces__msg__SpeedSolve__Sequence__are_equal(const rm_decision_interfaces__msg__SpeedSolve__Sequence * lhs, const rm_decision_interfaces__msg__SpeedSolve__Sequence * rhs)
{
  if (!lhs || !rhs) {
    return false;
  }
  if (lhs->size != rhs->size) {
    return false;
  }
  for (size_t i = 0; i < lhs->size; ++i) {
    if (!rm_decision_interfaces__msg__SpeedSolve__are_equal(&(lhs->data[i]), &(rhs->data[i]))) {
      return false;
    }
  }
  return true;
}

bool
rm_decision_interfaces__msg__SpeedSolve__Sequence__copy(
  const rm_decision_interfaces__msg__SpeedSolve__Sequence * input,
  rm_decision_interfaces__msg__SpeedSolve__Sequence * output)
{
  if (!input || !output) {
    return false;
  }
  if (output->capacity < input->size) {
    const size_t allocation_size =
      input->size * sizeof(rm_decision_interfaces__msg__SpeedSolve);
    rcutils_allocator_t allocator = rcutils_get_default_allocator();
    rm_decision_interfaces__msg__SpeedSolve * data =
      (rm_decision_interfaces__msg__SpeedSolve *)allocator.reallocate(
      output->data, allocation_size, allocator.state);
    if (!data) {
      return false;
    }
    // If reallocation succeeded, memory may or may not have been moved
    // to fulfill the allocation request, invalidating output->data.
    output->data = data;
    for (size_t i = output->capacity; i < input->size; ++i) {
      if (!rm_decision_interfaces__msg__SpeedSolve__init(&output->data[i])) {
        // If initialization of any new item fails, roll back
        // all previously initialized items. Existing items
        // in output are to be left unmodified.
        for (; i-- > output->capacity; ) {
          rm_decision_interfaces__msg__SpeedSolve__fini(&output->data[i]);
        }
        return false;
      }
    }
    output->capacity = input->size;
  }
  output->size = input->size;
  for (size_t i = 0; i < input->size; ++i) {
    if (!rm_decision_interfaces__msg__SpeedSolve__copy(
        &(input->data[i]), &(output->data[i])))
    {
      return false;
    }
  }
  return true;
}
