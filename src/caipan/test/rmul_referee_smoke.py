#!/usr/bin/env python3
"""Isolated RMUL referee regression; source install/setup.bash first.
Runs only caipan, never navigation/serial/hardware. Domain defaults to 219.
"""
import os
os.environ.setdefault('ROS_DOMAIN_ID', '219')
os.environ['ROS_LOCALHOST_ONLY'] = '1'
import argparse
import subprocess
import time
from pathlib import Path
import rclpy
from rclpy.parameter import Parameter
from rcl_interfaces.srv import SetParameters
from rm_decision_interfaces.msg import RobotStatus


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument('--executable', required=True)
    parser.add_argument('--log', default='/tmp/rmul-referee-smoke.log')
    args = parser.parse_args()
    rclpy.init()
    node = rclpy.create_node('rmul_audit_probe')
    samples = []
    sub = node.create_subscription(RobotStatus, '/rmul_audit/status', samples.append, 100)
    client = node.create_client(SetParameters, '/rmul_audit_referee/set_parameters')
    checks = []

    def wait_for(predicate, timeout=5.0):
        end = time.monotonic() + timeout
        while time.monotonic() < end:
            rclpy.spin_once(node, timeout_sec=0.05)
            if samples and predicate(samples[-1]):
                return samples[-1]
        raise AssertionError('Timed out waiting for expected status')

    def set_params(**values):
        req = SetParameters.Request()
        req.parameters = [Parameter(k, value=v).to_parameter_msg() for k, v in values.items()]
        future = client.call_async(req)
        rclpy.spin_until_future_complete(node, future, timeout_sec=5)
        assert future.done() and future.result() is not None
        for result in future.result().results:
            assert result.successful, result.reason

    def check(name, predicate, timeout=5):
        msg = wait_for(predicate, timeout)
        checks.append(name)
        print('PASS:', name, flush=True)
        return msg

    log = Path(args.log).open('w')
    process = subprocess.Popen([
        str(Path(args.executable).resolve()), '--ros-args', '-r', '__node:=rmul_audit_referee',
        '-p', 'output_topic:=/rmul_audit/status', '-p', 'game_process:=1',
    ], stdout=log, stderr=subprocess.STDOUT)
    try:
        assert client.wait_for_service(timeout_sec=8), 'referee parameter service unavailable'
        check('standard defaults 7/400/750/300 and rmul unknown-only extensions', lambda m:
              m.robot_id == 7 and m.current_hp == 400 and m.bullets_fired == 750 and m.remain_time == 300
              and m.center_ours_progress == -1 and m.center_enemy_progress == -1
              and m.enemy_on_highland_num == 255 and m.enemy_in_center_num == 255
              and m.virtual_state == 255 and m.tunnel_buff_active == 255)
        set_params(center_ours_progress=5, center_ours_on=True, center_enemy_on=True,
                   own_highland_enemy_progress=5, own_highland_enemy_on=True,
                   game_process=4)
        first = check('contested activation preserves own control; both highland owners available', lambda m:
                      m.center_owner == 1 and m.center_activation == 3 and m.own_highland_owner == 2
                      and m.own_highland_activation == 2 and m.enemy_highland_owner == 0)
        check('score deductions remain consistent with preserved control', lambda m:
              m.enemy_control_score < first.enemy_control_score and m.our_control_score < first.our_control_score)
        check('real mode never leaks internal progress or injected enemy counts', lambda m:
              m.center_ours_progress == -1 and m.own_highland_enemy_progress == -1)
        set_params(enemy_on_highland_num=3, enemy_in_center_num=1,
                   trigger_tunnel_buff=True, virtual_state=1)
        check('injected truth remains hidden in rmul mode', lambda m:
              m.enemy_on_highland_num == 255 and m.enemy_in_center_num == 255
              and m.virtual_state == 255 and m.tunnel_buff_active == 255)
        set_params(zone_report_mode='none')
        check('none masks zones, not independent control scores', lambda m:
              m.center_owner == 255 and m.center_activation == 255
              and m.our_control_score != 65535 and m.enemy_control_score != 65535)
        set_params(zone_report_mode='full')
        check('full is explicit truth debug mode', lambda m:
              m.center_ours_progress == 5 and m.center_owner == 1 and m.center_activation == 3
              and m.enemy_on_highland_num == 3 and m.virtual_state == 1)
        set_params(current_hp=0, shooter_heat=90, on_own_supply=False,
                   center_ours_on=False, center_enemy_on=False,
                   own_highland_enemy_on=False, reset_zones=True)
        check('death clears heat before publishing', lambda m: m.current_hp == 0 and m.shooter_heat == 0)
        check('first respawn returns 80 HP and weak truth only in full', lambda m:
              m.current_hp == 80 and m.virtual_state == 1, 7)
        set_params(on_own_supply=True)
        check('current supply detection clears weakness and heals', lambda m:
              m.virtual_state == 0 and m.current_hp > 80 and m.own_supply_rfid == 1)
        set_params(zone_report_mode='rmul', remain_time=2)
        check('countdown reaches zero and ends match', lambda m: m.remain_time == 0 and m.game_process == 5, 6)
        set_params(game_process=1, remain_time=20)
        check('explicit scenario time override works', lambda m: m.remain_time == 20 and m.game_process == 1)
        stamp0 = samples[-1].stamp.sec
        check('non-running phase does not count down', lambda m: m.stamp.sec > stamp0 + 1 and m.remain_time == 20, 4)
        print(f'PASS {len(checks)} referee regression checks; log={args.log}', flush=True)
    finally:
        process.terminate()
        try:
            process.wait(timeout=5)
        except subprocess.TimeoutExpired:
            process.kill()
            process.wait(timeout=5)
        log.close()
        node.destroy_subscription(sub)
        node.destroy_node()
        rclpy.shutdown()


if __name__ == '__main__':
    main()
