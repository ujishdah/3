# generated from rosidl_generator_py/resource/_idl.py.em
# with input from rm_decision_interfaces:msg/RobotStatus.idl
# generated code does not contain a copyright notice


# Import statements for member types

import builtins  # noqa: E402, I100

import math  # noqa: E402, I100

import rosidl_parser.definition  # noqa: E402, I100


class Metaclass_RobotStatus(type):
    """Metaclass of message 'RobotStatus'."""

    _CREATE_ROS_MESSAGE = None
    _CONVERT_FROM_PY = None
    _CONVERT_TO_PY = None
    _DESTROY_ROS_MESSAGE = None
    _TYPE_SUPPORT = None

    __constants = {
    }

    @classmethod
    def __import_type_support__(cls):
        try:
            from rosidl_generator_py import import_type_support
            module = import_type_support('rm_decision_interfaces')
        except ImportError:
            import logging
            import traceback
            logger = logging.getLogger(
                'rm_decision_interfaces.msg.RobotStatus')
            logger.debug(
                'Failed to import needed modules for type support:\n' +
                traceback.format_exc())
        else:
            cls._CREATE_ROS_MESSAGE = module.create_ros_message_msg__msg__robot_status
            cls._CONVERT_FROM_PY = module.convert_from_py_msg__msg__robot_status
            cls._CONVERT_TO_PY = module.convert_to_py_msg__msg__robot_status
            cls._TYPE_SUPPORT = module.type_support_msg__msg__robot_status
            cls._DESTROY_ROS_MESSAGE = module.destroy_ros_message_msg__msg__robot_status

            from builtin_interfaces.msg import Time
            if Time.__class__._TYPE_SUPPORT is None:
                Time.__class__.__import_type_support__()

    @classmethod
    def __prepare__(cls, name, bases, **kwargs):
        # list constant names here so that they appear in the help text of
        # the message class under "Data and other attributes defined here:"
        # as well as populate each message instance
        return {
            'CENTER_OURS_PROGRESS__DEFAULT': -1,
            'CENTER_ENEMY_PROGRESS__DEFAULT': -1,
            'OWN_HIGHLAND_OURS_PROGRESS__DEFAULT': -1,
            'OWN_HIGHLAND_ENEMY_PROGRESS__DEFAULT': -1,
            'ENEMY_HIGHLAND_OURS_PROGRESS__DEFAULT': -1,
            'ENEMY_HIGHLAND_ENEMY_PROGRESS__DEFAULT': -1,
            'CENTER_OWNER__DEFAULT': 255,
            'OWN_HIGHLAND_OWNER__DEFAULT': 255,
            'ENEMY_HIGHLAND_OWNER__DEFAULT': 255,
            'OUR_CONTROL_SCORE__DEFAULT': 65535,
            'ENEMY_CONTROL_SCORE__DEFAULT': 65535,
            'TUNNEL_BUFF_ACTIVE__DEFAULT': 255,
            'TUNNEL_BUFF_REMAINING_S__DEFAULT': 0,
            'VIRTUAL_STATE__DEFAULT': 255,
            'ENEMY_ON_HIGHLAND_NUM__DEFAULT': 255,
            'ENEMY_IN_CENTER_NUM__DEFAULT': 255,
            'CENTER_ACTIVATION__DEFAULT': 255,
            'OWN_HIGHLAND_ACTIVATION__DEFAULT': 255,
            'ENEMY_HIGHLAND_ACTIVATION__DEFAULT': 255,
            'OWN_SUPPLY_RFID__DEFAULT': 255,
        }

    @property
    def CENTER_OURS_PROGRESS__DEFAULT(cls):
        """Return default value for message field 'center_ours_progress'."""
        return -1

    @property
    def CENTER_ENEMY_PROGRESS__DEFAULT(cls):
        """Return default value for message field 'center_enemy_progress'."""
        return -1

    @property
    def OWN_HIGHLAND_OURS_PROGRESS__DEFAULT(cls):
        """Return default value for message field 'own_highland_ours_progress'."""
        return -1

    @property
    def OWN_HIGHLAND_ENEMY_PROGRESS__DEFAULT(cls):
        """Return default value for message field 'own_highland_enemy_progress'."""
        return -1

    @property
    def ENEMY_HIGHLAND_OURS_PROGRESS__DEFAULT(cls):
        """Return default value for message field 'enemy_highland_ours_progress'."""
        return -1

    @property
    def ENEMY_HIGHLAND_ENEMY_PROGRESS__DEFAULT(cls):
        """Return default value for message field 'enemy_highland_enemy_progress'."""
        return -1

    @property
    def CENTER_OWNER__DEFAULT(cls):
        """Return default value for message field 'center_owner'."""
        return 255

    @property
    def OWN_HIGHLAND_OWNER__DEFAULT(cls):
        """Return default value for message field 'own_highland_owner'."""
        return 255

    @property
    def ENEMY_HIGHLAND_OWNER__DEFAULT(cls):
        """Return default value for message field 'enemy_highland_owner'."""
        return 255

    @property
    def OUR_CONTROL_SCORE__DEFAULT(cls):
        """Return default value for message field 'our_control_score'."""
        return 65535

    @property
    def ENEMY_CONTROL_SCORE__DEFAULT(cls):
        """Return default value for message field 'enemy_control_score'."""
        return 65535

    @property
    def TUNNEL_BUFF_ACTIVE__DEFAULT(cls):
        """Return default value for message field 'tunnel_buff_active'."""
        return 255

    @property
    def TUNNEL_BUFF_REMAINING_S__DEFAULT(cls):
        """Return default value for message field 'tunnel_buff_remaining_s'."""
        return 0

    @property
    def VIRTUAL_STATE__DEFAULT(cls):
        """Return default value for message field 'virtual_state'."""
        return 255

    @property
    def ENEMY_ON_HIGHLAND_NUM__DEFAULT(cls):
        """Return default value for message field 'enemy_on_highland_num'."""
        return 255

    @property
    def ENEMY_IN_CENTER_NUM__DEFAULT(cls):
        """Return default value for message field 'enemy_in_center_num'."""
        return 255

    @property
    def CENTER_ACTIVATION__DEFAULT(cls):
        """Return default value for message field 'center_activation'."""
        return 255

    @property
    def OWN_HIGHLAND_ACTIVATION__DEFAULT(cls):
        """Return default value for message field 'own_highland_activation'."""
        return 255

    @property
    def ENEMY_HIGHLAND_ACTIVATION__DEFAULT(cls):
        """Return default value for message field 'enemy_highland_activation'."""
        return 255

    @property
    def OWN_SUPPLY_RFID__DEFAULT(cls):
        """Return default value for message field 'own_supply_rfid'."""
        return 255


class RobotStatus(metaclass=Metaclass_RobotStatus):
    """Message class 'RobotStatus'."""

    __slots__ = [
        '_robot_id',
        '_current_hp',
        '_friend_colcor',
        '_shooter_heat',
        '_remain_time',
        '_game_process',
        '_hit_warning',
        '_base_virtual_shield',
        '_resurrection',
        '_outpost_hp',
        '_enemy_outpost_hp',
        '_base_hp',
        '_enemy_base_hp',
        '_bullets_fired',
        '_remaining_energy',
        '_energy_rune',
        '_self_aim',
        '_target_x',
        '_target_y',
        '_radar_set',
        '_radar_x',
        '_radar_y',
        '_ext_x',
        '_ext_y',
        '_aim_x',
        '_aim_y',
        '_mode',
        '_distance_3d',
        '_center_ours_progress',
        '_center_enemy_progress',
        '_own_highland_ours_progress',
        '_own_highland_enemy_progress',
        '_enemy_highland_ours_progress',
        '_enemy_highland_enemy_progress',
        '_center_owner',
        '_own_highland_owner',
        '_enemy_highland_owner',
        '_our_control_score',
        '_enemy_control_score',
        '_tunnel_buff_active',
        '_tunnel_buff_remaining_s',
        '_virtual_state',
        '_enemy_on_highland_num',
        '_enemy_in_center_num',
        '_stamp',
        '_center_activation',
        '_own_highland_activation',
        '_enemy_highland_activation',
        '_zone_stamp',
        '_own_supply_rfid',
    ]

    _fields_and_field_types = {
        'robot_id': 'uint8',
        'current_hp': 'uint16',
        'friend_colcor': 'boolean',
        'shooter_heat': 'uint16',
        'remain_time': 'uint16',
        'game_process': 'uint8',
        'hit_warning': 'uint8',
        'base_virtual_shield': 'uint8',
        'resurrection': 'uint8',
        'outpost_hp': 'uint16',
        'enemy_outpost_hp': 'uint16',
        'base_hp': 'uint16',
        'enemy_base_hp': 'uint16',
        'bullets_fired': 'uint16',
        'remaining_energy': 'uint16',
        'energy_rune': 'uint8',
        'self_aim': 'uint8',
        'target_x': 'double',
        'target_y': 'double',
        'radar_set': 'uint8',
        'radar_x': 'double',
        'radar_y': 'double',
        'ext_x': 'double',
        'ext_y': 'double',
        'aim_x': 'double',
        'aim_y': 'double',
        'mode': 'int16',
        'distance_3d': 'double',
        'center_ours_progress': 'int8',
        'center_enemy_progress': 'int8',
        'own_highland_ours_progress': 'int8',
        'own_highland_enemy_progress': 'int8',
        'enemy_highland_ours_progress': 'int8',
        'enemy_highland_enemy_progress': 'int8',
        'center_owner': 'uint8',
        'own_highland_owner': 'uint8',
        'enemy_highland_owner': 'uint8',
        'our_control_score': 'uint16',
        'enemy_control_score': 'uint16',
        'tunnel_buff_active': 'uint8',
        'tunnel_buff_remaining_s': 'uint16',
        'virtual_state': 'uint8',
        'enemy_on_highland_num': 'uint8',
        'enemy_in_center_num': 'uint8',
        'stamp': 'builtin_interfaces/Time',
        'center_activation': 'uint8',
        'own_highland_activation': 'uint8',
        'enemy_highland_activation': 'uint8',
        'zone_stamp': 'builtin_interfaces/Time',
        'own_supply_rfid': 'uint8',
    }

    SLOT_TYPES = (
        rosidl_parser.definition.BasicType('uint8'),  # noqa: E501
        rosidl_parser.definition.BasicType('uint16'),  # noqa: E501
        rosidl_parser.definition.BasicType('boolean'),  # noqa: E501
        rosidl_parser.definition.BasicType('uint16'),  # noqa: E501
        rosidl_parser.definition.BasicType('uint16'),  # noqa: E501
        rosidl_parser.definition.BasicType('uint8'),  # noqa: E501
        rosidl_parser.definition.BasicType('uint8'),  # noqa: E501
        rosidl_parser.definition.BasicType('uint8'),  # noqa: E501
        rosidl_parser.definition.BasicType('uint8'),  # noqa: E501
        rosidl_parser.definition.BasicType('uint16'),  # noqa: E501
        rosidl_parser.definition.BasicType('uint16'),  # noqa: E501
        rosidl_parser.definition.BasicType('uint16'),  # noqa: E501
        rosidl_parser.definition.BasicType('uint16'),  # noqa: E501
        rosidl_parser.definition.BasicType('uint16'),  # noqa: E501
        rosidl_parser.definition.BasicType('uint16'),  # noqa: E501
        rosidl_parser.definition.BasicType('uint8'),  # noqa: E501
        rosidl_parser.definition.BasicType('uint8'),  # noqa: E501
        rosidl_parser.definition.BasicType('double'),  # noqa: E501
        rosidl_parser.definition.BasicType('double'),  # noqa: E501
        rosidl_parser.definition.BasicType('uint8'),  # noqa: E501
        rosidl_parser.definition.BasicType('double'),  # noqa: E501
        rosidl_parser.definition.BasicType('double'),  # noqa: E501
        rosidl_parser.definition.BasicType('double'),  # noqa: E501
        rosidl_parser.definition.BasicType('double'),  # noqa: E501
        rosidl_parser.definition.BasicType('double'),  # noqa: E501
        rosidl_parser.definition.BasicType('double'),  # noqa: E501
        rosidl_parser.definition.BasicType('int16'),  # noqa: E501
        rosidl_parser.definition.BasicType('double'),  # noqa: E501
        rosidl_parser.definition.BasicType('int8'),  # noqa: E501
        rosidl_parser.definition.BasicType('int8'),  # noqa: E501
        rosidl_parser.definition.BasicType('int8'),  # noqa: E501
        rosidl_parser.definition.BasicType('int8'),  # noqa: E501
        rosidl_parser.definition.BasicType('int8'),  # noqa: E501
        rosidl_parser.definition.BasicType('int8'),  # noqa: E501
        rosidl_parser.definition.BasicType('uint8'),  # noqa: E501
        rosidl_parser.definition.BasicType('uint8'),  # noqa: E501
        rosidl_parser.definition.BasicType('uint8'),  # noqa: E501
        rosidl_parser.definition.BasicType('uint16'),  # noqa: E501
        rosidl_parser.definition.BasicType('uint16'),  # noqa: E501
        rosidl_parser.definition.BasicType('uint8'),  # noqa: E501
        rosidl_parser.definition.BasicType('uint16'),  # noqa: E501
        rosidl_parser.definition.BasicType('uint8'),  # noqa: E501
        rosidl_parser.definition.BasicType('uint8'),  # noqa: E501
        rosidl_parser.definition.BasicType('uint8'),  # noqa: E501
        rosidl_parser.definition.NamespacedType(['builtin_interfaces', 'msg'], 'Time'),  # noqa: E501
        rosidl_parser.definition.BasicType('uint8'),  # noqa: E501
        rosidl_parser.definition.BasicType('uint8'),  # noqa: E501
        rosidl_parser.definition.BasicType('uint8'),  # noqa: E501
        rosidl_parser.definition.NamespacedType(['builtin_interfaces', 'msg'], 'Time'),  # noqa: E501
        rosidl_parser.definition.BasicType('uint8'),  # noqa: E501
    )

    def __init__(self, **kwargs):
        assert all('_' + key in self.__slots__ for key in kwargs.keys()), \
            'Invalid arguments passed to constructor: %s' % \
            ', '.join(sorted(k for k in kwargs.keys() if '_' + k not in self.__slots__))
        self.robot_id = kwargs.get('robot_id', int())
        self.current_hp = kwargs.get('current_hp', int())
        self.friend_colcor = kwargs.get('friend_colcor', bool())
        self.shooter_heat = kwargs.get('shooter_heat', int())
        self.remain_time = kwargs.get('remain_time', int())
        self.game_process = kwargs.get('game_process', int())
        self.hit_warning = kwargs.get('hit_warning', int())
        self.base_virtual_shield = kwargs.get('base_virtual_shield', int())
        self.resurrection = kwargs.get('resurrection', int())
        self.outpost_hp = kwargs.get('outpost_hp', int())
        self.enemy_outpost_hp = kwargs.get('enemy_outpost_hp', int())
        self.base_hp = kwargs.get('base_hp', int())
        self.enemy_base_hp = kwargs.get('enemy_base_hp', int())
        self.bullets_fired = kwargs.get('bullets_fired', int())
        self.remaining_energy = kwargs.get('remaining_energy', int())
        self.energy_rune = kwargs.get('energy_rune', int())
        self.self_aim = kwargs.get('self_aim', int())
        self.target_x = kwargs.get('target_x', float())
        self.target_y = kwargs.get('target_y', float())
        self.radar_set = kwargs.get('radar_set', int())
        self.radar_x = kwargs.get('radar_x', float())
        self.radar_y = kwargs.get('radar_y', float())
        self.ext_x = kwargs.get('ext_x', float())
        self.ext_y = kwargs.get('ext_y', float())
        self.aim_x = kwargs.get('aim_x', float())
        self.aim_y = kwargs.get('aim_y', float())
        self.mode = kwargs.get('mode', int())
        self.distance_3d = kwargs.get('distance_3d', float())
        self.center_ours_progress = kwargs.get(
            'center_ours_progress', RobotStatus.CENTER_OURS_PROGRESS__DEFAULT)
        self.center_enemy_progress = kwargs.get(
            'center_enemy_progress', RobotStatus.CENTER_ENEMY_PROGRESS__DEFAULT)
        self.own_highland_ours_progress = kwargs.get(
            'own_highland_ours_progress', RobotStatus.OWN_HIGHLAND_OURS_PROGRESS__DEFAULT)
        self.own_highland_enemy_progress = kwargs.get(
            'own_highland_enemy_progress', RobotStatus.OWN_HIGHLAND_ENEMY_PROGRESS__DEFAULT)
        self.enemy_highland_ours_progress = kwargs.get(
            'enemy_highland_ours_progress', RobotStatus.ENEMY_HIGHLAND_OURS_PROGRESS__DEFAULT)
        self.enemy_highland_enemy_progress = kwargs.get(
            'enemy_highland_enemy_progress', RobotStatus.ENEMY_HIGHLAND_ENEMY_PROGRESS__DEFAULT)
        self.center_owner = kwargs.get(
            'center_owner', RobotStatus.CENTER_OWNER__DEFAULT)
        self.own_highland_owner = kwargs.get(
            'own_highland_owner', RobotStatus.OWN_HIGHLAND_OWNER__DEFAULT)
        self.enemy_highland_owner = kwargs.get(
            'enemy_highland_owner', RobotStatus.ENEMY_HIGHLAND_OWNER__DEFAULT)
        self.our_control_score = kwargs.get(
            'our_control_score', RobotStatus.OUR_CONTROL_SCORE__DEFAULT)
        self.enemy_control_score = kwargs.get(
            'enemy_control_score', RobotStatus.ENEMY_CONTROL_SCORE__DEFAULT)
        self.tunnel_buff_active = kwargs.get(
            'tunnel_buff_active', RobotStatus.TUNNEL_BUFF_ACTIVE__DEFAULT)
        self.tunnel_buff_remaining_s = kwargs.get(
            'tunnel_buff_remaining_s', RobotStatus.TUNNEL_BUFF_REMAINING_S__DEFAULT)
        self.virtual_state = kwargs.get(
            'virtual_state', RobotStatus.VIRTUAL_STATE__DEFAULT)
        self.enemy_on_highland_num = kwargs.get(
            'enemy_on_highland_num', RobotStatus.ENEMY_ON_HIGHLAND_NUM__DEFAULT)
        self.enemy_in_center_num = kwargs.get(
            'enemy_in_center_num', RobotStatus.ENEMY_IN_CENTER_NUM__DEFAULT)
        from builtin_interfaces.msg import Time
        self.stamp = kwargs.get('stamp', Time())
        self.center_activation = kwargs.get(
            'center_activation', RobotStatus.CENTER_ACTIVATION__DEFAULT)
        self.own_highland_activation = kwargs.get(
            'own_highland_activation', RobotStatus.OWN_HIGHLAND_ACTIVATION__DEFAULT)
        self.enemy_highland_activation = kwargs.get(
            'enemy_highland_activation', RobotStatus.ENEMY_HIGHLAND_ACTIVATION__DEFAULT)
        from builtin_interfaces.msg import Time
        self.zone_stamp = kwargs.get('zone_stamp', Time())
        self.own_supply_rfid = kwargs.get(
            'own_supply_rfid', RobotStatus.OWN_SUPPLY_RFID__DEFAULT)

    def __repr__(self):
        typename = self.__class__.__module__.split('.')
        typename.pop()
        typename.append(self.__class__.__name__)
        args = []
        for s, t in zip(self.__slots__, self.SLOT_TYPES):
            field = getattr(self, s)
            fieldstr = repr(field)
            # We use Python array type for fields that can be directly stored
            # in them, and "normal" sequences for everything else.  If it is
            # a type that we store in an array, strip off the 'array' portion.
            if (
                isinstance(t, rosidl_parser.definition.AbstractSequence) and
                isinstance(t.value_type, rosidl_parser.definition.BasicType) and
                t.value_type.typename in ['float', 'double', 'int8', 'uint8', 'int16', 'uint16', 'int32', 'uint32', 'int64', 'uint64']
            ):
                if len(field) == 0:
                    fieldstr = '[]'
                else:
                    assert fieldstr.startswith('array(')
                    prefix = "array('X', "
                    suffix = ')'
                    fieldstr = fieldstr[len(prefix):-len(suffix)]
            args.append(s[1:] + '=' + fieldstr)
        return '%s(%s)' % ('.'.join(typename), ', '.join(args))

    def __eq__(self, other):
        if not isinstance(other, self.__class__):
            return False
        if self.robot_id != other.robot_id:
            return False
        if self.current_hp != other.current_hp:
            return False
        if self.friend_colcor != other.friend_colcor:
            return False
        if self.shooter_heat != other.shooter_heat:
            return False
        if self.remain_time != other.remain_time:
            return False
        if self.game_process != other.game_process:
            return False
        if self.hit_warning != other.hit_warning:
            return False
        if self.base_virtual_shield != other.base_virtual_shield:
            return False
        if self.resurrection != other.resurrection:
            return False
        if self.outpost_hp != other.outpost_hp:
            return False
        if self.enemy_outpost_hp != other.enemy_outpost_hp:
            return False
        if self.base_hp != other.base_hp:
            return False
        if self.enemy_base_hp != other.enemy_base_hp:
            return False
        if self.bullets_fired != other.bullets_fired:
            return False
        if self.remaining_energy != other.remaining_energy:
            return False
        if self.energy_rune != other.energy_rune:
            return False
        if self.self_aim != other.self_aim:
            return False
        if self.target_x != other.target_x:
            return False
        if self.target_y != other.target_y:
            return False
        if self.radar_set != other.radar_set:
            return False
        if self.radar_x != other.radar_x:
            return False
        if self.radar_y != other.radar_y:
            return False
        if self.ext_x != other.ext_x:
            return False
        if self.ext_y != other.ext_y:
            return False
        if self.aim_x != other.aim_x:
            return False
        if self.aim_y != other.aim_y:
            return False
        if self.mode != other.mode:
            return False
        if self.distance_3d != other.distance_3d:
            return False
        if self.center_ours_progress != other.center_ours_progress:
            return False
        if self.center_enemy_progress != other.center_enemy_progress:
            return False
        if self.own_highland_ours_progress != other.own_highland_ours_progress:
            return False
        if self.own_highland_enemy_progress != other.own_highland_enemy_progress:
            return False
        if self.enemy_highland_ours_progress != other.enemy_highland_ours_progress:
            return False
        if self.enemy_highland_enemy_progress != other.enemy_highland_enemy_progress:
            return False
        if self.center_owner != other.center_owner:
            return False
        if self.own_highland_owner != other.own_highland_owner:
            return False
        if self.enemy_highland_owner != other.enemy_highland_owner:
            return False
        if self.our_control_score != other.our_control_score:
            return False
        if self.enemy_control_score != other.enemy_control_score:
            return False
        if self.tunnel_buff_active != other.tunnel_buff_active:
            return False
        if self.tunnel_buff_remaining_s != other.tunnel_buff_remaining_s:
            return False
        if self.virtual_state != other.virtual_state:
            return False
        if self.enemy_on_highland_num != other.enemy_on_highland_num:
            return False
        if self.enemy_in_center_num != other.enemy_in_center_num:
            return False
        if self.stamp != other.stamp:
            return False
        if self.center_activation != other.center_activation:
            return False
        if self.own_highland_activation != other.own_highland_activation:
            return False
        if self.enemy_highland_activation != other.enemy_highland_activation:
            return False
        if self.zone_stamp != other.zone_stamp:
            return False
        if self.own_supply_rfid != other.own_supply_rfid:
            return False
        return True

    @classmethod
    def get_fields_and_field_types(cls):
        from copy import copy
        return copy(cls._fields_and_field_types)

    @builtins.property
    def robot_id(self):
        """Message field 'robot_id'."""
        return self._robot_id

    @robot_id.setter
    def robot_id(self, value):
        if __debug__:
            assert \
                isinstance(value, int), \
                "The 'robot_id' field must be of type 'int'"
            assert value >= 0 and value < 256, \
                "The 'robot_id' field must be an unsigned integer in [0, 255]"
        self._robot_id = value

    @builtins.property
    def current_hp(self):
        """Message field 'current_hp'."""
        return self._current_hp

    @current_hp.setter
    def current_hp(self, value):
        if __debug__:
            assert \
                isinstance(value, int), \
                "The 'current_hp' field must be of type 'int'"
            assert value >= 0 and value < 65536, \
                "The 'current_hp' field must be an unsigned integer in [0, 65535]"
        self._current_hp = value

    @builtins.property
    def friend_colcor(self):
        """Message field 'friend_colcor'."""
        return self._friend_colcor

    @friend_colcor.setter
    def friend_colcor(self, value):
        if __debug__:
            assert \
                isinstance(value, bool), \
                "The 'friend_colcor' field must be of type 'bool'"
        self._friend_colcor = value

    @builtins.property
    def shooter_heat(self):
        """Message field 'shooter_heat'."""
        return self._shooter_heat

    @shooter_heat.setter
    def shooter_heat(self, value):
        if __debug__:
            assert \
                isinstance(value, int), \
                "The 'shooter_heat' field must be of type 'int'"
            assert value >= 0 and value < 65536, \
                "The 'shooter_heat' field must be an unsigned integer in [0, 65535]"
        self._shooter_heat = value

    @builtins.property
    def remain_time(self):
        """Message field 'remain_time'."""
        return self._remain_time

    @remain_time.setter
    def remain_time(self, value):
        if __debug__:
            assert \
                isinstance(value, int), \
                "The 'remain_time' field must be of type 'int'"
            assert value >= 0 and value < 65536, \
                "The 'remain_time' field must be an unsigned integer in [0, 65535]"
        self._remain_time = value

    @builtins.property
    def game_process(self):
        """Message field 'game_process'."""
        return self._game_process

    @game_process.setter
    def game_process(self, value):
        if __debug__:
            assert \
                isinstance(value, int), \
                "The 'game_process' field must be of type 'int'"
            assert value >= 0 and value < 256, \
                "The 'game_process' field must be an unsigned integer in [0, 255]"
        self._game_process = value

    @builtins.property
    def hit_warning(self):
        """Message field 'hit_warning'."""
        return self._hit_warning

    @hit_warning.setter
    def hit_warning(self, value):
        if __debug__:
            assert \
                isinstance(value, int), \
                "The 'hit_warning' field must be of type 'int'"
            assert value >= 0 and value < 256, \
                "The 'hit_warning' field must be an unsigned integer in [0, 255]"
        self._hit_warning = value

    @builtins.property
    def base_virtual_shield(self):
        """Message field 'base_virtual_shield'."""
        return self._base_virtual_shield

    @base_virtual_shield.setter
    def base_virtual_shield(self, value):
        if __debug__:
            assert \
                isinstance(value, int), \
                "The 'base_virtual_shield' field must be of type 'int'"
            assert value >= 0 and value < 256, \
                "The 'base_virtual_shield' field must be an unsigned integer in [0, 255]"
        self._base_virtual_shield = value

    @builtins.property
    def resurrection(self):
        """Message field 'resurrection'."""
        return self._resurrection

    @resurrection.setter
    def resurrection(self, value):
        if __debug__:
            assert \
                isinstance(value, int), \
                "The 'resurrection' field must be of type 'int'"
            assert value >= 0 and value < 256, \
                "The 'resurrection' field must be an unsigned integer in [0, 255]"
        self._resurrection = value

    @builtins.property
    def outpost_hp(self):
        """Message field 'outpost_hp'."""
        return self._outpost_hp

    @outpost_hp.setter
    def outpost_hp(self, value):
        if __debug__:
            assert \
                isinstance(value, int), \
                "The 'outpost_hp' field must be of type 'int'"
            assert value >= 0 and value < 65536, \
                "The 'outpost_hp' field must be an unsigned integer in [0, 65535]"
        self._outpost_hp = value

    @builtins.property
    def enemy_outpost_hp(self):
        """Message field 'enemy_outpost_hp'."""
        return self._enemy_outpost_hp

    @enemy_outpost_hp.setter
    def enemy_outpost_hp(self, value):
        if __debug__:
            assert \
                isinstance(value, int), \
                "The 'enemy_outpost_hp' field must be of type 'int'"
            assert value >= 0 and value < 65536, \
                "The 'enemy_outpost_hp' field must be an unsigned integer in [0, 65535]"
        self._enemy_outpost_hp = value

    @builtins.property
    def base_hp(self):
        """Message field 'base_hp'."""
        return self._base_hp

    @base_hp.setter
    def base_hp(self, value):
        if __debug__:
            assert \
                isinstance(value, int), \
                "The 'base_hp' field must be of type 'int'"
            assert value >= 0 and value < 65536, \
                "The 'base_hp' field must be an unsigned integer in [0, 65535]"
        self._base_hp = value

    @builtins.property
    def enemy_base_hp(self):
        """Message field 'enemy_base_hp'."""
        return self._enemy_base_hp

    @enemy_base_hp.setter
    def enemy_base_hp(self, value):
        if __debug__:
            assert \
                isinstance(value, int), \
                "The 'enemy_base_hp' field must be of type 'int'"
            assert value >= 0 and value < 65536, \
                "The 'enemy_base_hp' field must be an unsigned integer in [0, 65535]"
        self._enemy_base_hp = value

    @builtins.property
    def bullets_fired(self):
        """Message field 'bullets_fired'."""
        return self._bullets_fired

    @bullets_fired.setter
    def bullets_fired(self, value):
        if __debug__:
            assert \
                isinstance(value, int), \
                "The 'bullets_fired' field must be of type 'int'"
            assert value >= 0 and value < 65536, \
                "The 'bullets_fired' field must be an unsigned integer in [0, 65535]"
        self._bullets_fired = value

    @builtins.property
    def remaining_energy(self):
        """Message field 'remaining_energy'."""
        return self._remaining_energy

    @remaining_energy.setter
    def remaining_energy(self, value):
        if __debug__:
            assert \
                isinstance(value, int), \
                "The 'remaining_energy' field must be of type 'int'"
            assert value >= 0 and value < 65536, \
                "The 'remaining_energy' field must be an unsigned integer in [0, 65535]"
        self._remaining_energy = value

    @builtins.property
    def energy_rune(self):
        """Message field 'energy_rune'."""
        return self._energy_rune

    @energy_rune.setter
    def energy_rune(self, value):
        if __debug__:
            assert \
                isinstance(value, int), \
                "The 'energy_rune' field must be of type 'int'"
            assert value >= 0 and value < 256, \
                "The 'energy_rune' field must be an unsigned integer in [0, 255]"
        self._energy_rune = value

    @builtins.property
    def self_aim(self):
        """Message field 'self_aim'."""
        return self._self_aim

    @self_aim.setter
    def self_aim(self, value):
        if __debug__:
            assert \
                isinstance(value, int), \
                "The 'self_aim' field must be of type 'int'"
            assert value >= 0 and value < 256, \
                "The 'self_aim' field must be an unsigned integer in [0, 255]"
        self._self_aim = value

    @builtins.property
    def target_x(self):
        """Message field 'target_x'."""
        return self._target_x

    @target_x.setter
    def target_x(self, value):
        if __debug__:
            assert \
                isinstance(value, float), \
                "The 'target_x' field must be of type 'float'"
            assert not (value < -1.7976931348623157e+308 or value > 1.7976931348623157e+308) or math.isinf(value), \
                "The 'target_x' field must be a double in [-1.7976931348623157e+308, 1.7976931348623157e+308]"
        self._target_x = value

    @builtins.property
    def target_y(self):
        """Message field 'target_y'."""
        return self._target_y

    @target_y.setter
    def target_y(self, value):
        if __debug__:
            assert \
                isinstance(value, float), \
                "The 'target_y' field must be of type 'float'"
            assert not (value < -1.7976931348623157e+308 or value > 1.7976931348623157e+308) or math.isinf(value), \
                "The 'target_y' field must be a double in [-1.7976931348623157e+308, 1.7976931348623157e+308]"
        self._target_y = value

    @builtins.property
    def radar_set(self):
        """Message field 'radar_set'."""
        return self._radar_set

    @radar_set.setter
    def radar_set(self, value):
        if __debug__:
            assert \
                isinstance(value, int), \
                "The 'radar_set' field must be of type 'int'"
            assert value >= 0 and value < 256, \
                "The 'radar_set' field must be an unsigned integer in [0, 255]"
        self._radar_set = value

    @builtins.property
    def radar_x(self):
        """Message field 'radar_x'."""
        return self._radar_x

    @radar_x.setter
    def radar_x(self, value):
        if __debug__:
            assert \
                isinstance(value, float), \
                "The 'radar_x' field must be of type 'float'"
            assert not (value < -1.7976931348623157e+308 or value > 1.7976931348623157e+308) or math.isinf(value), \
                "The 'radar_x' field must be a double in [-1.7976931348623157e+308, 1.7976931348623157e+308]"
        self._radar_x = value

    @builtins.property
    def radar_y(self):
        """Message field 'radar_y'."""
        return self._radar_y

    @radar_y.setter
    def radar_y(self, value):
        if __debug__:
            assert \
                isinstance(value, float), \
                "The 'radar_y' field must be of type 'float'"
            assert not (value < -1.7976931348623157e+308 or value > 1.7976931348623157e+308) or math.isinf(value), \
                "The 'radar_y' field must be a double in [-1.7976931348623157e+308, 1.7976931348623157e+308]"
        self._radar_y = value

    @builtins.property
    def ext_x(self):
        """Message field 'ext_x'."""
        return self._ext_x

    @ext_x.setter
    def ext_x(self, value):
        if __debug__:
            assert \
                isinstance(value, float), \
                "The 'ext_x' field must be of type 'float'"
            assert not (value < -1.7976931348623157e+308 or value > 1.7976931348623157e+308) or math.isinf(value), \
                "The 'ext_x' field must be a double in [-1.7976931348623157e+308, 1.7976931348623157e+308]"
        self._ext_x = value

    @builtins.property
    def ext_y(self):
        """Message field 'ext_y'."""
        return self._ext_y

    @ext_y.setter
    def ext_y(self, value):
        if __debug__:
            assert \
                isinstance(value, float), \
                "The 'ext_y' field must be of type 'float'"
            assert not (value < -1.7976931348623157e+308 or value > 1.7976931348623157e+308) or math.isinf(value), \
                "The 'ext_y' field must be a double in [-1.7976931348623157e+308, 1.7976931348623157e+308]"
        self._ext_y = value

    @builtins.property
    def aim_x(self):
        """Message field 'aim_x'."""
        return self._aim_x

    @aim_x.setter
    def aim_x(self, value):
        if __debug__:
            assert \
                isinstance(value, float), \
                "The 'aim_x' field must be of type 'float'"
            assert not (value < -1.7976931348623157e+308 or value > 1.7976931348623157e+308) or math.isinf(value), \
                "The 'aim_x' field must be a double in [-1.7976931348623157e+308, 1.7976931348623157e+308]"
        self._aim_x = value

    @builtins.property
    def aim_y(self):
        """Message field 'aim_y'."""
        return self._aim_y

    @aim_y.setter
    def aim_y(self, value):
        if __debug__:
            assert \
                isinstance(value, float), \
                "The 'aim_y' field must be of type 'float'"
            assert not (value < -1.7976931348623157e+308 or value > 1.7976931348623157e+308) or math.isinf(value), \
                "The 'aim_y' field must be a double in [-1.7976931348623157e+308, 1.7976931348623157e+308]"
        self._aim_y = value

    @builtins.property
    def mode(self):
        """Message field 'mode'."""
        return self._mode

    @mode.setter
    def mode(self, value):
        if __debug__:
            assert \
                isinstance(value, int), \
                "The 'mode' field must be of type 'int'"
            assert value >= -32768 and value < 32768, \
                "The 'mode' field must be an integer in [-32768, 32767]"
        self._mode = value

    @builtins.property
    def distance_3d(self):
        """Message field 'distance_3d'."""
        return self._distance_3d

    @distance_3d.setter
    def distance_3d(self, value):
        if __debug__:
            assert \
                isinstance(value, float), \
                "The 'distance_3d' field must be of type 'float'"
            assert not (value < -1.7976931348623157e+308 or value > 1.7976931348623157e+308) or math.isinf(value), \
                "The 'distance_3d' field must be a double in [-1.7976931348623157e+308, 1.7976931348623157e+308]"
        self._distance_3d = value

    @builtins.property
    def center_ours_progress(self):
        """Message field 'center_ours_progress'."""
        return self._center_ours_progress

    @center_ours_progress.setter
    def center_ours_progress(self, value):
        if __debug__:
            assert \
                isinstance(value, int), \
                "The 'center_ours_progress' field must be of type 'int'"
            assert value >= -128 and value < 128, \
                "The 'center_ours_progress' field must be an integer in [-128, 127]"
        self._center_ours_progress = value

    @builtins.property
    def center_enemy_progress(self):
        """Message field 'center_enemy_progress'."""
        return self._center_enemy_progress

    @center_enemy_progress.setter
    def center_enemy_progress(self, value):
        if __debug__:
            assert \
                isinstance(value, int), \
                "The 'center_enemy_progress' field must be of type 'int'"
            assert value >= -128 and value < 128, \
                "The 'center_enemy_progress' field must be an integer in [-128, 127]"
        self._center_enemy_progress = value

    @builtins.property
    def own_highland_ours_progress(self):
        """Message field 'own_highland_ours_progress'."""
        return self._own_highland_ours_progress

    @own_highland_ours_progress.setter
    def own_highland_ours_progress(self, value):
        if __debug__:
            assert \
                isinstance(value, int), \
                "The 'own_highland_ours_progress' field must be of type 'int'"
            assert value >= -128 and value < 128, \
                "The 'own_highland_ours_progress' field must be an integer in [-128, 127]"
        self._own_highland_ours_progress = value

    @builtins.property
    def own_highland_enemy_progress(self):
        """Message field 'own_highland_enemy_progress'."""
        return self._own_highland_enemy_progress

    @own_highland_enemy_progress.setter
    def own_highland_enemy_progress(self, value):
        if __debug__:
            assert \
                isinstance(value, int), \
                "The 'own_highland_enemy_progress' field must be of type 'int'"
            assert value >= -128 and value < 128, \
                "The 'own_highland_enemy_progress' field must be an integer in [-128, 127]"
        self._own_highland_enemy_progress = value

    @builtins.property
    def enemy_highland_ours_progress(self):
        """Message field 'enemy_highland_ours_progress'."""
        return self._enemy_highland_ours_progress

    @enemy_highland_ours_progress.setter
    def enemy_highland_ours_progress(self, value):
        if __debug__:
            assert \
                isinstance(value, int), \
                "The 'enemy_highland_ours_progress' field must be of type 'int'"
            assert value >= -128 and value < 128, \
                "The 'enemy_highland_ours_progress' field must be an integer in [-128, 127]"
        self._enemy_highland_ours_progress = value

    @builtins.property
    def enemy_highland_enemy_progress(self):
        """Message field 'enemy_highland_enemy_progress'."""
        return self._enemy_highland_enemy_progress

    @enemy_highland_enemy_progress.setter
    def enemy_highland_enemy_progress(self, value):
        if __debug__:
            assert \
                isinstance(value, int), \
                "The 'enemy_highland_enemy_progress' field must be of type 'int'"
            assert value >= -128 and value < 128, \
                "The 'enemy_highland_enemy_progress' field must be an integer in [-128, 127]"
        self._enemy_highland_enemy_progress = value

    @builtins.property
    def center_owner(self):
        """Message field 'center_owner'."""
        return self._center_owner

    @center_owner.setter
    def center_owner(self, value):
        if __debug__:
            assert \
                isinstance(value, int), \
                "The 'center_owner' field must be of type 'int'"
            assert value >= 0 and value < 256, \
                "The 'center_owner' field must be an unsigned integer in [0, 255]"
        self._center_owner = value

    @builtins.property
    def own_highland_owner(self):
        """Message field 'own_highland_owner'."""
        return self._own_highland_owner

    @own_highland_owner.setter
    def own_highland_owner(self, value):
        if __debug__:
            assert \
                isinstance(value, int), \
                "The 'own_highland_owner' field must be of type 'int'"
            assert value >= 0 and value < 256, \
                "The 'own_highland_owner' field must be an unsigned integer in [0, 255]"
        self._own_highland_owner = value

    @builtins.property
    def enemy_highland_owner(self):
        """Message field 'enemy_highland_owner'."""
        return self._enemy_highland_owner

    @enemy_highland_owner.setter
    def enemy_highland_owner(self, value):
        if __debug__:
            assert \
                isinstance(value, int), \
                "The 'enemy_highland_owner' field must be of type 'int'"
            assert value >= 0 and value < 256, \
                "The 'enemy_highland_owner' field must be an unsigned integer in [0, 255]"
        self._enemy_highland_owner = value

    @builtins.property
    def our_control_score(self):
        """Message field 'our_control_score'."""
        return self._our_control_score

    @our_control_score.setter
    def our_control_score(self, value):
        if __debug__:
            assert \
                isinstance(value, int), \
                "The 'our_control_score' field must be of type 'int'"
            assert value >= 0 and value < 65536, \
                "The 'our_control_score' field must be an unsigned integer in [0, 65535]"
        self._our_control_score = value

    @builtins.property
    def enemy_control_score(self):
        """Message field 'enemy_control_score'."""
        return self._enemy_control_score

    @enemy_control_score.setter
    def enemy_control_score(self, value):
        if __debug__:
            assert \
                isinstance(value, int), \
                "The 'enemy_control_score' field must be of type 'int'"
            assert value >= 0 and value < 65536, \
                "The 'enemy_control_score' field must be an unsigned integer in [0, 65535]"
        self._enemy_control_score = value

    @builtins.property
    def tunnel_buff_active(self):
        """Message field 'tunnel_buff_active'."""
        return self._tunnel_buff_active

    @tunnel_buff_active.setter
    def tunnel_buff_active(self, value):
        if __debug__:
            assert \
                isinstance(value, int), \
                "The 'tunnel_buff_active' field must be of type 'int'"
            assert value >= 0 and value < 256, \
                "The 'tunnel_buff_active' field must be an unsigned integer in [0, 255]"
        self._tunnel_buff_active = value

    @builtins.property
    def tunnel_buff_remaining_s(self):
        """Message field 'tunnel_buff_remaining_s'."""
        return self._tunnel_buff_remaining_s

    @tunnel_buff_remaining_s.setter
    def tunnel_buff_remaining_s(self, value):
        if __debug__:
            assert \
                isinstance(value, int), \
                "The 'tunnel_buff_remaining_s' field must be of type 'int'"
            assert value >= 0 and value < 65536, \
                "The 'tunnel_buff_remaining_s' field must be an unsigned integer in [0, 65535]"
        self._tunnel_buff_remaining_s = value

    @builtins.property
    def virtual_state(self):
        """Message field 'virtual_state'."""
        return self._virtual_state

    @virtual_state.setter
    def virtual_state(self, value):
        if __debug__:
            assert \
                isinstance(value, int), \
                "The 'virtual_state' field must be of type 'int'"
            assert value >= 0 and value < 256, \
                "The 'virtual_state' field must be an unsigned integer in [0, 255]"
        self._virtual_state = value

    @builtins.property
    def enemy_on_highland_num(self):
        """Message field 'enemy_on_highland_num'."""
        return self._enemy_on_highland_num

    @enemy_on_highland_num.setter
    def enemy_on_highland_num(self, value):
        if __debug__:
            assert \
                isinstance(value, int), \
                "The 'enemy_on_highland_num' field must be of type 'int'"
            assert value >= 0 and value < 256, \
                "The 'enemy_on_highland_num' field must be an unsigned integer in [0, 255]"
        self._enemy_on_highland_num = value

    @builtins.property
    def enemy_in_center_num(self):
        """Message field 'enemy_in_center_num'."""
        return self._enemy_in_center_num

    @enemy_in_center_num.setter
    def enemy_in_center_num(self, value):
        if __debug__:
            assert \
                isinstance(value, int), \
                "The 'enemy_in_center_num' field must be of type 'int'"
            assert value >= 0 and value < 256, \
                "The 'enemy_in_center_num' field must be an unsigned integer in [0, 255]"
        self._enemy_in_center_num = value

    @builtins.property
    def stamp(self):
        """Message field 'stamp'."""
        return self._stamp

    @stamp.setter
    def stamp(self, value):
        if __debug__:
            from builtin_interfaces.msg import Time
            assert \
                isinstance(value, Time), \
                "The 'stamp' field must be a sub message of type 'Time'"
        self._stamp = value

    @builtins.property
    def center_activation(self):
        """Message field 'center_activation'."""
        return self._center_activation

    @center_activation.setter
    def center_activation(self, value):
        if __debug__:
            assert \
                isinstance(value, int), \
                "The 'center_activation' field must be of type 'int'"
            assert value >= 0 and value < 256, \
                "The 'center_activation' field must be an unsigned integer in [0, 255]"
        self._center_activation = value

    @builtins.property
    def own_highland_activation(self):
        """Message field 'own_highland_activation'."""
        return self._own_highland_activation

    @own_highland_activation.setter
    def own_highland_activation(self, value):
        if __debug__:
            assert \
                isinstance(value, int), \
                "The 'own_highland_activation' field must be of type 'int'"
            assert value >= 0 and value < 256, \
                "The 'own_highland_activation' field must be an unsigned integer in [0, 255]"
        self._own_highland_activation = value

    @builtins.property
    def enemy_highland_activation(self):
        """Message field 'enemy_highland_activation'."""
        return self._enemy_highland_activation

    @enemy_highland_activation.setter
    def enemy_highland_activation(self, value):
        if __debug__:
            assert \
                isinstance(value, int), \
                "The 'enemy_highland_activation' field must be of type 'int'"
            assert value >= 0 and value < 256, \
                "The 'enemy_highland_activation' field must be an unsigned integer in [0, 255]"
        self._enemy_highland_activation = value

    @builtins.property
    def zone_stamp(self):
        """Message field 'zone_stamp'."""
        return self._zone_stamp

    @zone_stamp.setter
    def zone_stamp(self, value):
        if __debug__:
            from builtin_interfaces.msg import Time
            assert \
                isinstance(value, Time), \
                "The 'zone_stamp' field must be a sub message of type 'Time'"
        self._zone_stamp = value

    @builtins.property
    def own_supply_rfid(self):
        """Message field 'own_supply_rfid'."""
        return self._own_supply_rfid

    @own_supply_rfid.setter
    def own_supply_rfid(self, value):
        if __debug__:
            assert \
                isinstance(value, int), \
                "The 'own_supply_rfid' field must be of type 'int'"
            assert value >= 0 and value < 256, \
                "The 'own_supply_rfid' field must be an unsigned integer in [0, 255]"
        self._own_supply_rfid = value
