// generated from rosidl_generator_py/resource/_idl_support.c.em
// with input from rm_decision_interfaces:msg/SpeedSolve.idl
// generated code does not contain a copyright notice
#define NPY_NO_DEPRECATED_API NPY_1_7_API_VERSION
#include <Python.h>
#include <stdbool.h>
#ifndef _WIN32
# pragma GCC diagnostic push
# pragma GCC diagnostic ignored "-Wunused-function"
#endif
#include "numpy/ndarrayobject.h"
#ifndef _WIN32
# pragma GCC diagnostic pop
#endif
#include "rosidl_runtime_c/visibility_control.h"
#include "rm_decision_interfaces/msg/detail/speed_solve__struct.h"
#include "rm_decision_interfaces/msg/detail/speed_solve__functions.h"


ROSIDL_GENERATOR_C_EXPORT
bool rm_decision_interfaces__msg__speed_solve__convert_from_py(PyObject * _pymsg, void * _ros_message)
{
  // check that the passed message is of the expected Python class
  {
    char full_classname_dest[51];
    {
      char * class_name = NULL;
      char * module_name = NULL;
      {
        PyObject * class_attr = PyObject_GetAttrString(_pymsg, "__class__");
        if (class_attr) {
          PyObject * name_attr = PyObject_GetAttrString(class_attr, "__name__");
          if (name_attr) {
            class_name = (char *)PyUnicode_1BYTE_DATA(name_attr);
            Py_DECREF(name_attr);
          }
          PyObject * module_attr = PyObject_GetAttrString(class_attr, "__module__");
          if (module_attr) {
            module_name = (char *)PyUnicode_1BYTE_DATA(module_attr);
            Py_DECREF(module_attr);
          }
          Py_DECREF(class_attr);
        }
      }
      if (!class_name || !module_name) {
        return false;
      }
      snprintf(full_classname_dest, sizeof(full_classname_dest), "%s.%s", module_name, class_name);
    }
    assert(strncmp("rm_decision_interfaces.msg._speed_solve.SpeedSolve", full_classname_dest, 50) == 0);
  }
  rm_decision_interfaces__msg__SpeedSolve * ros_message = _ros_message;
  {  // yaw_angle
    PyObject * field = PyObject_GetAttrString(_pymsg, "yaw_angle");
    if (!field) {
      return false;
    }
    assert(PyFloat_Check(field));
    ros_message->yaw_angle = PyFloat_AS_DOUBLE(field);
    Py_DECREF(field);
  }
  {  // speed_linear_x
    PyObject * field = PyObject_GetAttrString(_pymsg, "speed_linear_x");
    if (!field) {
      return false;
    }
    assert(PyFloat_Check(field));
    ros_message->speed_linear_x = PyFloat_AS_DOUBLE(field);
    Py_DECREF(field);
  }
  {  // speed_linear_y
    PyObject * field = PyObject_GetAttrString(_pymsg, "speed_linear_y");
    if (!field) {
      return false;
    }
    assert(PyFloat_Check(field));
    ros_message->speed_linear_y = PyFloat_AS_DOUBLE(field);
    Py_DECREF(field);
  }
  {  // speed_angular_z
    PyObject * field = PyObject_GetAttrString(_pymsg, "speed_angular_z");
    if (!field) {
      return false;
    }
    assert(PyFloat_Check(field));
    ros_message->speed_angular_z = PyFloat_AS_DOUBLE(field);
    Py_DECREF(field);
  }

  return true;
}

ROSIDL_GENERATOR_C_EXPORT
PyObject * rm_decision_interfaces__msg__speed_solve__convert_to_py(void * raw_ros_message)
{
  /* NOTE(esteve): Call constructor of SpeedSolve */
  PyObject * _pymessage = NULL;
  {
    PyObject * pymessage_module = PyImport_ImportModule("rm_decision_interfaces.msg._speed_solve");
    assert(pymessage_module);
    PyObject * pymessage_class = PyObject_GetAttrString(pymessage_module, "SpeedSolve");
    assert(pymessage_class);
    Py_DECREF(pymessage_module);
    _pymessage = PyObject_CallObject(pymessage_class, NULL);
    Py_DECREF(pymessage_class);
    if (!_pymessage) {
      return NULL;
    }
  }
  rm_decision_interfaces__msg__SpeedSolve * ros_message = (rm_decision_interfaces__msg__SpeedSolve *)raw_ros_message;
  {  // yaw_angle
    PyObject * field = NULL;
    field = PyFloat_FromDouble(ros_message->yaw_angle);
    {
      int rc = PyObject_SetAttrString(_pymessage, "yaw_angle", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // speed_linear_x
    PyObject * field = NULL;
    field = PyFloat_FromDouble(ros_message->speed_linear_x);
    {
      int rc = PyObject_SetAttrString(_pymessage, "speed_linear_x", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // speed_linear_y
    PyObject * field = NULL;
    field = PyFloat_FromDouble(ros_message->speed_linear_y);
    {
      int rc = PyObject_SetAttrString(_pymessage, "speed_linear_y", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // speed_angular_z
    PyObject * field = NULL;
    field = PyFloat_FromDouble(ros_message->speed_angular_z);
    {
      int rc = PyObject_SetAttrString(_pymessage, "speed_angular_z", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }

  // ownership of _pymessage is transferred to the caller
  return _pymessage;
}
