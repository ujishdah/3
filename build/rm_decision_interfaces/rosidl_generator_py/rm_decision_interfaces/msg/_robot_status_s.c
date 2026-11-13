// generated from rosidl_generator_py/resource/_idl_support.c.em
// with input from rm_decision_interfaces:msg/RobotStatus.idl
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
#include "rm_decision_interfaces/msg/detail/robot_status__struct.h"
#include "rm_decision_interfaces/msg/detail/robot_status__functions.h"

ROSIDL_GENERATOR_C_IMPORT
bool builtin_interfaces__msg__time__convert_from_py(PyObject * _pymsg, void * _ros_message);
ROSIDL_GENERATOR_C_IMPORT
PyObject * builtin_interfaces__msg__time__convert_to_py(void * raw_ros_message);
ROSIDL_GENERATOR_C_IMPORT
bool builtin_interfaces__msg__time__convert_from_py(PyObject * _pymsg, void * _ros_message);
ROSIDL_GENERATOR_C_IMPORT
PyObject * builtin_interfaces__msg__time__convert_to_py(void * raw_ros_message);

ROSIDL_GENERATOR_C_EXPORT
bool rm_decision_interfaces__msg__robot_status__convert_from_py(PyObject * _pymsg, void * _ros_message)
{
  // check that the passed message is of the expected Python class
  {
    char full_classname_dest[53];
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
    assert(strncmp("rm_decision_interfaces.msg._robot_status.RobotStatus", full_classname_dest, 52) == 0);
  }
  rm_decision_interfaces__msg__RobotStatus * ros_message = _ros_message;
  {  // robot_id
    PyObject * field = PyObject_GetAttrString(_pymsg, "robot_id");
    if (!field) {
      return false;
    }
    assert(PyLong_Check(field));
    ros_message->robot_id = (uint8_t)PyLong_AsUnsignedLong(field);
    Py_DECREF(field);
  }
  {  // current_hp
    PyObject * field = PyObject_GetAttrString(_pymsg, "current_hp");
    if (!field) {
      return false;
    }
    assert(PyLong_Check(field));
    ros_message->current_hp = (uint16_t)PyLong_AsUnsignedLong(field);
    Py_DECREF(field);
  }
  {  // friend_colcor
    PyObject * field = PyObject_GetAttrString(_pymsg, "friend_colcor");
    if (!field) {
      return false;
    }
    assert(PyBool_Check(field));
    ros_message->friend_colcor = (Py_True == field);
    Py_DECREF(field);
  }
  {  // shooter_heat
    PyObject * field = PyObject_GetAttrString(_pymsg, "shooter_heat");
    if (!field) {
      return false;
    }
    assert(PyLong_Check(field));
    ros_message->shooter_heat = (uint16_t)PyLong_AsUnsignedLong(field);
    Py_DECREF(field);
  }
  {  // remain_time
    PyObject * field = PyObject_GetAttrString(_pymsg, "remain_time");
    if (!field) {
      return false;
    }
    assert(PyLong_Check(field));
    ros_message->remain_time = (uint16_t)PyLong_AsUnsignedLong(field);
    Py_DECREF(field);
  }
  {  // game_process
    PyObject * field = PyObject_GetAttrString(_pymsg, "game_process");
    if (!field) {
      return false;
    }
    assert(PyLong_Check(field));
    ros_message->game_process = (uint8_t)PyLong_AsUnsignedLong(field);
    Py_DECREF(field);
  }
  {  // hit_warning
    PyObject * field = PyObject_GetAttrString(_pymsg, "hit_warning");
    if (!field) {
      return false;
    }
    assert(PyLong_Check(field));
    ros_message->hit_warning = (uint8_t)PyLong_AsUnsignedLong(field);
    Py_DECREF(field);
  }
  {  // base_virtual_shield
    PyObject * field = PyObject_GetAttrString(_pymsg, "base_virtual_shield");
    if (!field) {
      return false;
    }
    assert(PyLong_Check(field));
    ros_message->base_virtual_shield = (uint8_t)PyLong_AsUnsignedLong(field);
    Py_DECREF(field);
  }
  {  // resurrection
    PyObject * field = PyObject_GetAttrString(_pymsg, "resurrection");
    if (!field) {
      return false;
    }
    assert(PyLong_Check(field));
    ros_message->resurrection = (uint8_t)PyLong_AsUnsignedLong(field);
    Py_DECREF(field);
  }
  {  // outpost_hp
    PyObject * field = PyObject_GetAttrString(_pymsg, "outpost_hp");
    if (!field) {
      return false;
    }
    assert(PyLong_Check(field));
    ros_message->outpost_hp = (uint16_t)PyLong_AsUnsignedLong(field);
    Py_DECREF(field);
  }
  {  // enemy_outpost_hp
    PyObject * field = PyObject_GetAttrString(_pymsg, "enemy_outpost_hp");
    if (!field) {
      return false;
    }
    assert(PyLong_Check(field));
    ros_message->enemy_outpost_hp = (uint16_t)PyLong_AsUnsignedLong(field);
    Py_DECREF(field);
  }
  {  // base_hp
    PyObject * field = PyObject_GetAttrString(_pymsg, "base_hp");
    if (!field) {
      return false;
    }
    assert(PyLong_Check(field));
    ros_message->base_hp = (uint16_t)PyLong_AsUnsignedLong(field);
    Py_DECREF(field);
  }
  {  // enemy_base_hp
    PyObject * field = PyObject_GetAttrString(_pymsg, "enemy_base_hp");
    if (!field) {
      return false;
    }
    assert(PyLong_Check(field));
    ros_message->enemy_base_hp = (uint16_t)PyLong_AsUnsignedLong(field);
    Py_DECREF(field);
  }
  {  // bullets_fired
    PyObject * field = PyObject_GetAttrString(_pymsg, "bullets_fired");
    if (!field) {
      return false;
    }
    assert(PyLong_Check(field));
    ros_message->bullets_fired = (uint16_t)PyLong_AsUnsignedLong(field);
    Py_DECREF(field);
  }
  {  // remaining_energy
    PyObject * field = PyObject_GetAttrString(_pymsg, "remaining_energy");
    if (!field) {
      return false;
    }
    assert(PyLong_Check(field));
    ros_message->remaining_energy = (uint16_t)PyLong_AsUnsignedLong(field);
    Py_DECREF(field);
  }
  {  // energy_rune
    PyObject * field = PyObject_GetAttrString(_pymsg, "energy_rune");
    if (!field) {
      return false;
    }
    assert(PyLong_Check(field));
    ros_message->energy_rune = (uint8_t)PyLong_AsUnsignedLong(field);
    Py_DECREF(field);
  }
  {  // self_aim
    PyObject * field = PyObject_GetAttrString(_pymsg, "self_aim");
    if (!field) {
      return false;
    }
    assert(PyLong_Check(field));
    ros_message->self_aim = (uint8_t)PyLong_AsUnsignedLong(field);
    Py_DECREF(field);
  }
  {  // target_x
    PyObject * field = PyObject_GetAttrString(_pymsg, "target_x");
    if (!field) {
      return false;
    }
    assert(PyFloat_Check(field));
    ros_message->target_x = PyFloat_AS_DOUBLE(field);
    Py_DECREF(field);
  }
  {  // target_y
    PyObject * field = PyObject_GetAttrString(_pymsg, "target_y");
    if (!field) {
      return false;
    }
    assert(PyFloat_Check(field));
    ros_message->target_y = PyFloat_AS_DOUBLE(field);
    Py_DECREF(field);
  }
  {  // radar_set
    PyObject * field = PyObject_GetAttrString(_pymsg, "radar_set");
    if (!field) {
      return false;
    }
    assert(PyLong_Check(field));
    ros_message->radar_set = (uint8_t)PyLong_AsUnsignedLong(field);
    Py_DECREF(field);
  }
  {  // radar_x
    PyObject * field = PyObject_GetAttrString(_pymsg, "radar_x");
    if (!field) {
      return false;
    }
    assert(PyFloat_Check(field));
    ros_message->radar_x = PyFloat_AS_DOUBLE(field);
    Py_DECREF(field);
  }
  {  // radar_y
    PyObject * field = PyObject_GetAttrString(_pymsg, "radar_y");
    if (!field) {
      return false;
    }
    assert(PyFloat_Check(field));
    ros_message->radar_y = PyFloat_AS_DOUBLE(field);
    Py_DECREF(field);
  }
  {  // ext_x
    PyObject * field = PyObject_GetAttrString(_pymsg, "ext_x");
    if (!field) {
      return false;
    }
    assert(PyFloat_Check(field));
    ros_message->ext_x = PyFloat_AS_DOUBLE(field);
    Py_DECREF(field);
  }
  {  // ext_y
    PyObject * field = PyObject_GetAttrString(_pymsg, "ext_y");
    if (!field) {
      return false;
    }
    assert(PyFloat_Check(field));
    ros_message->ext_y = PyFloat_AS_DOUBLE(field);
    Py_DECREF(field);
  }
  {  // aim_x
    PyObject * field = PyObject_GetAttrString(_pymsg, "aim_x");
    if (!field) {
      return false;
    }
    assert(PyFloat_Check(field));
    ros_message->aim_x = PyFloat_AS_DOUBLE(field);
    Py_DECREF(field);
  }
  {  // aim_y
    PyObject * field = PyObject_GetAttrString(_pymsg, "aim_y");
    if (!field) {
      return false;
    }
    assert(PyFloat_Check(field));
    ros_message->aim_y = PyFloat_AS_DOUBLE(field);
    Py_DECREF(field);
  }
  {  // mode
    PyObject * field = PyObject_GetAttrString(_pymsg, "mode");
    if (!field) {
      return false;
    }
    assert(PyLong_Check(field));
    ros_message->mode = (int16_t)PyLong_AsLong(field);
    Py_DECREF(field);
  }
  {  // distance_3d
    PyObject * field = PyObject_GetAttrString(_pymsg, "distance_3d");
    if (!field) {
      return false;
    }
    assert(PyFloat_Check(field));
    ros_message->distance_3d = PyFloat_AS_DOUBLE(field);
    Py_DECREF(field);
  }
  {  // center_ours_progress
    PyObject * field = PyObject_GetAttrString(_pymsg, "center_ours_progress");
    if (!field) {
      return false;
    }
    assert(PyLong_Check(field));
    ros_message->center_ours_progress = (int8_t)PyLong_AsLong(field);
    Py_DECREF(field);
  }
  {  // center_enemy_progress
    PyObject * field = PyObject_GetAttrString(_pymsg, "center_enemy_progress");
    if (!field) {
      return false;
    }
    assert(PyLong_Check(field));
    ros_message->center_enemy_progress = (int8_t)PyLong_AsLong(field);
    Py_DECREF(field);
  }
  {  // own_highland_ours_progress
    PyObject * field = PyObject_GetAttrString(_pymsg, "own_highland_ours_progress");
    if (!field) {
      return false;
    }
    assert(PyLong_Check(field));
    ros_message->own_highland_ours_progress = (int8_t)PyLong_AsLong(field);
    Py_DECREF(field);
  }
  {  // own_highland_enemy_progress
    PyObject * field = PyObject_GetAttrString(_pymsg, "own_highland_enemy_progress");
    if (!field) {
      return false;
    }
    assert(PyLong_Check(field));
    ros_message->own_highland_enemy_progress = (int8_t)PyLong_AsLong(field);
    Py_DECREF(field);
  }
  {  // enemy_highland_ours_progress
    PyObject * field = PyObject_GetAttrString(_pymsg, "enemy_highland_ours_progress");
    if (!field) {
      return false;
    }
    assert(PyLong_Check(field));
    ros_message->enemy_highland_ours_progress = (int8_t)PyLong_AsLong(field);
    Py_DECREF(field);
  }
  {  // enemy_highland_enemy_progress
    PyObject * field = PyObject_GetAttrString(_pymsg, "enemy_highland_enemy_progress");
    if (!field) {
      return false;
    }
    assert(PyLong_Check(field));
    ros_message->enemy_highland_enemy_progress = (int8_t)PyLong_AsLong(field);
    Py_DECREF(field);
  }
  {  // center_owner
    PyObject * field = PyObject_GetAttrString(_pymsg, "center_owner");
    if (!field) {
      return false;
    }
    assert(PyLong_Check(field));
    ros_message->center_owner = (uint8_t)PyLong_AsUnsignedLong(field);
    Py_DECREF(field);
  }
  {  // own_highland_owner
    PyObject * field = PyObject_GetAttrString(_pymsg, "own_highland_owner");
    if (!field) {
      return false;
    }
    assert(PyLong_Check(field));
    ros_message->own_highland_owner = (uint8_t)PyLong_AsUnsignedLong(field);
    Py_DECREF(field);
  }
  {  // enemy_highland_owner
    PyObject * field = PyObject_GetAttrString(_pymsg, "enemy_highland_owner");
    if (!field) {
      return false;
    }
    assert(PyLong_Check(field));
    ros_message->enemy_highland_owner = (uint8_t)PyLong_AsUnsignedLong(field);
    Py_DECREF(field);
  }
  {  // our_control_score
    PyObject * field = PyObject_GetAttrString(_pymsg, "our_control_score");
    if (!field) {
      return false;
    }
    assert(PyLong_Check(field));
    ros_message->our_control_score = (uint16_t)PyLong_AsUnsignedLong(field);
    Py_DECREF(field);
  }
  {  // enemy_control_score
    PyObject * field = PyObject_GetAttrString(_pymsg, "enemy_control_score");
    if (!field) {
      return false;
    }
    assert(PyLong_Check(field));
    ros_message->enemy_control_score = (uint16_t)PyLong_AsUnsignedLong(field);
    Py_DECREF(field);
  }
  {  // tunnel_buff_active
    PyObject * field = PyObject_GetAttrString(_pymsg, "tunnel_buff_active");
    if (!field) {
      return false;
    }
    assert(PyLong_Check(field));
    ros_message->tunnel_buff_active = (uint8_t)PyLong_AsUnsignedLong(field);
    Py_DECREF(field);
  }
  {  // tunnel_buff_remaining_s
    PyObject * field = PyObject_GetAttrString(_pymsg, "tunnel_buff_remaining_s");
    if (!field) {
      return false;
    }
    assert(PyLong_Check(field));
    ros_message->tunnel_buff_remaining_s = (uint16_t)PyLong_AsUnsignedLong(field);
    Py_DECREF(field);
  }
  {  // virtual_state
    PyObject * field = PyObject_GetAttrString(_pymsg, "virtual_state");
    if (!field) {
      return false;
    }
    assert(PyLong_Check(field));
    ros_message->virtual_state = (uint8_t)PyLong_AsUnsignedLong(field);
    Py_DECREF(field);
  }
  {  // enemy_on_highland_num
    PyObject * field = PyObject_GetAttrString(_pymsg, "enemy_on_highland_num");
    if (!field) {
      return false;
    }
    assert(PyLong_Check(field));
    ros_message->enemy_on_highland_num = (uint8_t)PyLong_AsUnsignedLong(field);
    Py_DECREF(field);
  }
  {  // enemy_in_center_num
    PyObject * field = PyObject_GetAttrString(_pymsg, "enemy_in_center_num");
    if (!field) {
      return false;
    }
    assert(PyLong_Check(field));
    ros_message->enemy_in_center_num = (uint8_t)PyLong_AsUnsignedLong(field);
    Py_DECREF(field);
  }
  {  // stamp
    PyObject * field = PyObject_GetAttrString(_pymsg, "stamp");
    if (!field) {
      return false;
    }
    if (!builtin_interfaces__msg__time__convert_from_py(field, &ros_message->stamp)) {
      Py_DECREF(field);
      return false;
    }
    Py_DECREF(field);
  }
  {  // center_activation
    PyObject * field = PyObject_GetAttrString(_pymsg, "center_activation");
    if (!field) {
      return false;
    }
    assert(PyLong_Check(field));
    ros_message->center_activation = (uint8_t)PyLong_AsUnsignedLong(field);
    Py_DECREF(field);
  }
  {  // own_highland_activation
    PyObject * field = PyObject_GetAttrString(_pymsg, "own_highland_activation");
    if (!field) {
      return false;
    }
    assert(PyLong_Check(field));
    ros_message->own_highland_activation = (uint8_t)PyLong_AsUnsignedLong(field);
    Py_DECREF(field);
  }
  {  // enemy_highland_activation
    PyObject * field = PyObject_GetAttrString(_pymsg, "enemy_highland_activation");
    if (!field) {
      return false;
    }
    assert(PyLong_Check(field));
    ros_message->enemy_highland_activation = (uint8_t)PyLong_AsUnsignedLong(field);
    Py_DECREF(field);
  }
  {  // zone_stamp
    PyObject * field = PyObject_GetAttrString(_pymsg, "zone_stamp");
    if (!field) {
      return false;
    }
    if (!builtin_interfaces__msg__time__convert_from_py(field, &ros_message->zone_stamp)) {
      Py_DECREF(field);
      return false;
    }
    Py_DECREF(field);
  }
  {  // own_supply_rfid
    PyObject * field = PyObject_GetAttrString(_pymsg, "own_supply_rfid");
    if (!field) {
      return false;
    }
    assert(PyLong_Check(field));
    ros_message->own_supply_rfid = (uint8_t)PyLong_AsUnsignedLong(field);
    Py_DECREF(field);
  }

  return true;
}

ROSIDL_GENERATOR_C_EXPORT
PyObject * rm_decision_interfaces__msg__robot_status__convert_to_py(void * raw_ros_message)
{
  /* NOTE(esteve): Call constructor of RobotStatus */
  PyObject * _pymessage = NULL;
  {
    PyObject * pymessage_module = PyImport_ImportModule("rm_decision_interfaces.msg._robot_status");
    assert(pymessage_module);
    PyObject * pymessage_class = PyObject_GetAttrString(pymessage_module, "RobotStatus");
    assert(pymessage_class);
    Py_DECREF(pymessage_module);
    _pymessage = PyObject_CallObject(pymessage_class, NULL);
    Py_DECREF(pymessage_class);
    if (!_pymessage) {
      return NULL;
    }
  }
  rm_decision_interfaces__msg__RobotStatus * ros_message = (rm_decision_interfaces__msg__RobotStatus *)raw_ros_message;
  {  // robot_id
    PyObject * field = NULL;
    field = PyLong_FromUnsignedLong(ros_message->robot_id);
    {
      int rc = PyObject_SetAttrString(_pymessage, "robot_id", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // current_hp
    PyObject * field = NULL;
    field = PyLong_FromUnsignedLong(ros_message->current_hp);
    {
      int rc = PyObject_SetAttrString(_pymessage, "current_hp", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // friend_colcor
    PyObject * field = NULL;
    field = PyBool_FromLong(ros_message->friend_colcor ? 1 : 0);
    {
      int rc = PyObject_SetAttrString(_pymessage, "friend_colcor", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // shooter_heat
    PyObject * field = NULL;
    field = PyLong_FromUnsignedLong(ros_message->shooter_heat);
    {
      int rc = PyObject_SetAttrString(_pymessage, "shooter_heat", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // remain_time
    PyObject * field = NULL;
    field = PyLong_FromUnsignedLong(ros_message->remain_time);
    {
      int rc = PyObject_SetAttrString(_pymessage, "remain_time", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // game_process
    PyObject * field = NULL;
    field = PyLong_FromUnsignedLong(ros_message->game_process);
    {
      int rc = PyObject_SetAttrString(_pymessage, "game_process", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // hit_warning
    PyObject * field = NULL;
    field = PyLong_FromUnsignedLong(ros_message->hit_warning);
    {
      int rc = PyObject_SetAttrString(_pymessage, "hit_warning", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // base_virtual_shield
    PyObject * field = NULL;
    field = PyLong_FromUnsignedLong(ros_message->base_virtual_shield);
    {
      int rc = PyObject_SetAttrString(_pymessage, "base_virtual_shield", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // resurrection
    PyObject * field = NULL;
    field = PyLong_FromUnsignedLong(ros_message->resurrection);
    {
      int rc = PyObject_SetAttrString(_pymessage, "resurrection", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // outpost_hp
    PyObject * field = NULL;
    field = PyLong_FromUnsignedLong(ros_message->outpost_hp);
    {
      int rc = PyObject_SetAttrString(_pymessage, "outpost_hp", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // enemy_outpost_hp
    PyObject * field = NULL;
    field = PyLong_FromUnsignedLong(ros_message->enemy_outpost_hp);
    {
      int rc = PyObject_SetAttrString(_pymessage, "enemy_outpost_hp", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // base_hp
    PyObject * field = NULL;
    field = PyLong_FromUnsignedLong(ros_message->base_hp);
    {
      int rc = PyObject_SetAttrString(_pymessage, "base_hp", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // enemy_base_hp
    PyObject * field = NULL;
    field = PyLong_FromUnsignedLong(ros_message->enemy_base_hp);
    {
      int rc = PyObject_SetAttrString(_pymessage, "enemy_base_hp", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // bullets_fired
    PyObject * field = NULL;
    field = PyLong_FromUnsignedLong(ros_message->bullets_fired);
    {
      int rc = PyObject_SetAttrString(_pymessage, "bullets_fired", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // remaining_energy
    PyObject * field = NULL;
    field = PyLong_FromUnsignedLong(ros_message->remaining_energy);
    {
      int rc = PyObject_SetAttrString(_pymessage, "remaining_energy", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // energy_rune
    PyObject * field = NULL;
    field = PyLong_FromUnsignedLong(ros_message->energy_rune);
    {
      int rc = PyObject_SetAttrString(_pymessage, "energy_rune", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // self_aim
    PyObject * field = NULL;
    field = PyLong_FromUnsignedLong(ros_message->self_aim);
    {
      int rc = PyObject_SetAttrString(_pymessage, "self_aim", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // target_x
    PyObject * field = NULL;
    field = PyFloat_FromDouble(ros_message->target_x);
    {
      int rc = PyObject_SetAttrString(_pymessage, "target_x", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // target_y
    PyObject * field = NULL;
    field = PyFloat_FromDouble(ros_message->target_y);
    {
      int rc = PyObject_SetAttrString(_pymessage, "target_y", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // radar_set
    PyObject * field = NULL;
    field = PyLong_FromUnsignedLong(ros_message->radar_set);
    {
      int rc = PyObject_SetAttrString(_pymessage, "radar_set", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // radar_x
    PyObject * field = NULL;
    field = PyFloat_FromDouble(ros_message->radar_x);
    {
      int rc = PyObject_SetAttrString(_pymessage, "radar_x", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // radar_y
    PyObject * field = NULL;
    field = PyFloat_FromDouble(ros_message->radar_y);
    {
      int rc = PyObject_SetAttrString(_pymessage, "radar_y", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // ext_x
    PyObject * field = NULL;
    field = PyFloat_FromDouble(ros_message->ext_x);
    {
      int rc = PyObject_SetAttrString(_pymessage, "ext_x", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // ext_y
    PyObject * field = NULL;
    field = PyFloat_FromDouble(ros_message->ext_y);
    {
      int rc = PyObject_SetAttrString(_pymessage, "ext_y", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // aim_x
    PyObject * field = NULL;
    field = PyFloat_FromDouble(ros_message->aim_x);
    {
      int rc = PyObject_SetAttrString(_pymessage, "aim_x", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // aim_y
    PyObject * field = NULL;
    field = PyFloat_FromDouble(ros_message->aim_y);
    {
      int rc = PyObject_SetAttrString(_pymessage, "aim_y", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // mode
    PyObject * field = NULL;
    field = PyLong_FromLong(ros_message->mode);
    {
      int rc = PyObject_SetAttrString(_pymessage, "mode", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // distance_3d
    PyObject * field = NULL;
    field = PyFloat_FromDouble(ros_message->distance_3d);
    {
      int rc = PyObject_SetAttrString(_pymessage, "distance_3d", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // center_ours_progress
    PyObject * field = NULL;
    field = PyLong_FromLong(ros_message->center_ours_progress);
    {
      int rc = PyObject_SetAttrString(_pymessage, "center_ours_progress", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // center_enemy_progress
    PyObject * field = NULL;
    field = PyLong_FromLong(ros_message->center_enemy_progress);
    {
      int rc = PyObject_SetAttrString(_pymessage, "center_enemy_progress", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // own_highland_ours_progress
    PyObject * field = NULL;
    field = PyLong_FromLong(ros_message->own_highland_ours_progress);
    {
      int rc = PyObject_SetAttrString(_pymessage, "own_highland_ours_progress", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // own_highland_enemy_progress
    PyObject * field = NULL;
    field = PyLong_FromLong(ros_message->own_highland_enemy_progress);
    {
      int rc = PyObject_SetAttrString(_pymessage, "own_highland_enemy_progress", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // enemy_highland_ours_progress
    PyObject * field = NULL;
    field = PyLong_FromLong(ros_message->enemy_highland_ours_progress);
    {
      int rc = PyObject_SetAttrString(_pymessage, "enemy_highland_ours_progress", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // enemy_highland_enemy_progress
    PyObject * field = NULL;
    field = PyLong_FromLong(ros_message->enemy_highland_enemy_progress);
    {
      int rc = PyObject_SetAttrString(_pymessage, "enemy_highland_enemy_progress", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // center_owner
    PyObject * field = NULL;
    field = PyLong_FromUnsignedLong(ros_message->center_owner);
    {
      int rc = PyObject_SetAttrString(_pymessage, "center_owner", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // own_highland_owner
    PyObject * field = NULL;
    field = PyLong_FromUnsignedLong(ros_message->own_highland_owner);
    {
      int rc = PyObject_SetAttrString(_pymessage, "own_highland_owner", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // enemy_highland_owner
    PyObject * field = NULL;
    field = PyLong_FromUnsignedLong(ros_message->enemy_highland_owner);
    {
      int rc = PyObject_SetAttrString(_pymessage, "enemy_highland_owner", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // our_control_score
    PyObject * field = NULL;
    field = PyLong_FromUnsignedLong(ros_message->our_control_score);
    {
      int rc = PyObject_SetAttrString(_pymessage, "our_control_score", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // enemy_control_score
    PyObject * field = NULL;
    field = PyLong_FromUnsignedLong(ros_message->enemy_control_score);
    {
      int rc = PyObject_SetAttrString(_pymessage, "enemy_control_score", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // tunnel_buff_active
    PyObject * field = NULL;
    field = PyLong_FromUnsignedLong(ros_message->tunnel_buff_active);
    {
      int rc = PyObject_SetAttrString(_pymessage, "tunnel_buff_active", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // tunnel_buff_remaining_s
    PyObject * field = NULL;
    field = PyLong_FromUnsignedLong(ros_message->tunnel_buff_remaining_s);
    {
      int rc = PyObject_SetAttrString(_pymessage, "tunnel_buff_remaining_s", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // virtual_state
    PyObject * field = NULL;
    field = PyLong_FromUnsignedLong(ros_message->virtual_state);
    {
      int rc = PyObject_SetAttrString(_pymessage, "virtual_state", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // enemy_on_highland_num
    PyObject * field = NULL;
    field = PyLong_FromUnsignedLong(ros_message->enemy_on_highland_num);
    {
      int rc = PyObject_SetAttrString(_pymessage, "enemy_on_highland_num", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // enemy_in_center_num
    PyObject * field = NULL;
    field = PyLong_FromUnsignedLong(ros_message->enemy_in_center_num);
    {
      int rc = PyObject_SetAttrString(_pymessage, "enemy_in_center_num", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // stamp
    PyObject * field = NULL;
    field = builtin_interfaces__msg__time__convert_to_py(&ros_message->stamp);
    if (!field) {
      return NULL;
    }
    {
      int rc = PyObject_SetAttrString(_pymessage, "stamp", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // center_activation
    PyObject * field = NULL;
    field = PyLong_FromUnsignedLong(ros_message->center_activation);
    {
      int rc = PyObject_SetAttrString(_pymessage, "center_activation", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // own_highland_activation
    PyObject * field = NULL;
    field = PyLong_FromUnsignedLong(ros_message->own_highland_activation);
    {
      int rc = PyObject_SetAttrString(_pymessage, "own_highland_activation", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // enemy_highland_activation
    PyObject * field = NULL;
    field = PyLong_FromUnsignedLong(ros_message->enemy_highland_activation);
    {
      int rc = PyObject_SetAttrString(_pymessage, "enemy_highland_activation", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // zone_stamp
    PyObject * field = NULL;
    field = builtin_interfaces__msg__time__convert_to_py(&ros_message->zone_stamp);
    if (!field) {
      return NULL;
    }
    {
      int rc = PyObject_SetAttrString(_pymessage, "zone_stamp", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // own_supply_rfid
    PyObject * field = NULL;
    field = PyLong_FromUnsignedLong(ros_message->own_supply_rfid);
    {
      int rc = PyObject_SetAttrString(_pymessage, "own_supply_rfid", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }

  // ownership of _pymessage is transferred to the caller
  return _pymessage;
}
