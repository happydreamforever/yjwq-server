#2018-05-16
#扩展top排行榜
ALTER TABLE `worldstatus`
	CHANGE COLUMN `toprank_data` `toprank_data` VARBINARY(3072) NOT NULL DEFAULT '' AFTER `activity_open_records`;
	
#2018-05-18
#删除角色跨服数据字段
ALTER TABLE `role_attr_detail3`
	DROP COLUMN `role_cross_data`;

#2018-05-18
#增加角色跨服数据字段
ALTER TABLE `role_attr_detail`
	ADD COLUMN `role_cross_data` VARBINARY(1024) NOT NULL DEFAULT '' AFTER `wing_data`;

#2018-06-26
#升星助力
ALTER TABLE `role_attr_detail6` ADD COLUMN `shengxingzhuli`  varbinary(32) NOT NULL DEFAULT '' AFTER `couple_mount_data`;

#2018-06-29
#扩展装备数据
ALTER TABLE `role_attr_detail4`
	CHANGE COLUMN `equipment_data` `equipment_data` VARBINARY(512) NOT NULL AFTER `mitama_data`;

#2018-06-29
#扩展兑换记录
ALTER TABLE `role_attr_detail2`
	CHANGE COLUMN `convert_record_data` `convert_record_data` VARBINARY(4096) NOT NULL DEFAULT '' AFTER `challenge_fb_data`;

#2018-07-05
#扩展卡牌数据
ALTER TABLE `role_attr_detail6` ADD COLUMN `card_data` varbinary(2048) NOT NULL AFTER `shengxingzhuli`;

#2018-07-07
#个人排行榜增加内玩标识
ALTER TABLE `personrank` ADD COLUMN `authority_type` tinyint(4) NOT NULL AFTER `flexible_ll`;

#2018-7-16
#天神护体/护国之力
ALTER TABLE `role_attr_detail6` ADD COLUMN `huguozhili` varbinary(256) NOT NULL AFTER `card_data`;

#2018-7-17
#角色跨服随机活动数据
ALTER TABLE `role_attr_detail6` ADD COLUMN `role_cross_rand_activity_data` varbinary(64) NOT NULL AFTER `huguozhili`;

#2018-7-17
#跨服随机活动全局字段
CREATE TABLE `worldstatus2`  (
  `idworldstatus2` bigint(20) NOT NULL AUTO_INCREMENT,
  `FOR_INDEX` bigint(20) NOT NULL DEFAULT 0,
  `cross_rand_activity_data` varbinary(1024) NOT NULL DEFAULT '',
  `cross_rand_activity_big_data` varbinary(1024) NOT NULL DEFAULT '',
  PRIMARY KEY (`idworldstatus2`) USING BTREE
) ENGINE = InnoDB CHARACTER SET = utf8 COLLATE = utf8_general_ci ROW_FORMAT = Compact;

#2018-07-23
#增加boss关注字段
ALTER TABLE `role_attr_detail6` ADD COLUMN `followboss_data`  varbinary(2048) NULL DEFAULT NULL AFTER `role_cross_rand_activity_data`;

#2018-08-02
#修改字段存储
#拓展随机活动数据字段拓展
ALTER TABLE `role_attr_detail5` DROP COLUMN `shizhuang_extend_param`;
ALTER TABLE `worldstatus` MODIFY COLUMN `rand_activity_data`  varbinary(51200) NOT NULL DEFAULT '' AFTER `challenge_field_data`;
ALTER TABLE `role_attr_detail6` ADD KEY `role_id_idx`(`role_id`) USING BTREE;
ALTER TABLE `role_attr_detail6` ADD COLUMN `shenqi_data`  varbinary(3264) NOT NULL AFTER `followboss_data`;
ALTER TABLE `role_attr_detail6` ADD COLUMN `shizhuang_extend_data`  varbinary(1024) NULL DEFAULT '' AFTER `shenqi_data`;

#2018-8-3
#拓展情缘数据
ALTER TABLE `globalrole` MODIFY COLUMN `qingyuan_global_data` varbinary(2048) NOT NULL DEFAULT '' AFTER `role_fighting_data`;
#增加天神，天神天赋数据
ALTER TABLE `role_attr_detail6` ADD COLUMN `greate_soldier_data` varbinary(4096) NOT NULL AFTER `shizhuang_extend_data`;
ALTER TABLE `role_attr_detail6` ADD COLUMN `talent` varbinary(1024) NOT NULL AFTER `greate_soldier_data`;
#添加婚宴全局数据
ALTER TABLE `worldstatus2` ADD COLUMN `wedding_data` varbinary(1024) DEFAULT NULL AFTER `cross_rand_activity_big_data`;

#2018-8-4
#天神天赋数据
ALTER TABLE `role_attr_detail6` MODIFY COLUMN `talent` varbinary(4096) NOT NULL AFTER `greate_soldier_data`;

#2018-08-10
#修改活跃数据字段大小
ALTER TABLE `role_attr_detail` MODIFY COLUMN `active_degree_data`  varbinary(512) NOT NULL DEFAULT '' AFTER `vip_data`;
update role_attr_detail set active_degree_data = '' where role_id > 0;

#2018-08-12
#清空符文数据
update role_attr_detail4 set rune_system = '' where role_id > 0;

#2018-08-13
# 清空竞技场全局数据
UPDATE worldstatus SET challenge_field_data = '';
# 清空竞技场个人数据
DELETE FROM challengeruser;

ALTER TABLE `role_attr_detail6` MODIFY COLUMN `followboss_data`  varbinary(2048) NOT NULL AFTER `role_cross_rand_activity_data`;
ALTER TABLE `role_attr_detail6` MODIFY COLUMN `shizhuang_extend_data`  varbinary(1024) NOT NULL AFTER `shenqi_data`;

ALTER TABLE `worldstatus2` MODIFY COLUMN `wedding_data`  varbinary(1024) NOT NULL AFTER `cross_rand_activity_big_data`;

#2018-8-24
#增加boss图鉴字段
ALTER TABLE `role_attr_detail6` ADD COLUMN `boss_handbook_data` varbinary(1024) NOT NULL AFTER `talent`;
#增加锁妖塔副本字段
ALTER TABLE `role_attr_detail6` ADD COLUMN `suoyaota_fb_data` varbinary(20480) NOT NULL AFTER `boss_handbook_data`;
#清空原来推图副本数据
UPDATE role_attr_detail5 SET tuitufb_data = '' where role_id > 0;

#2018-8-27
#增加腰饰头饰麒麟臂数据字段
ALTER TABLE `role_attr_detail6` ADD COLUMN `yaoshi_data` varbinary(512) NOT NULL AFTER `suoyaota_fb_data`;
ALTER TABLE `role_attr_detail6` ADD COLUMN `toushi_data` varbinary(512) NOT NULL AFTER `yaoshi_data`;
ALTER TABLE `role_attr_detail6` ADD COLUMN `qilinbi_data` varbinary(512) NOT NULL AFTER `toushi_data`;
# 一折抢购字段扩展
ALTER TABLE `role_attr_detail3` MODIFY COLUMN `discount_buy_data` varbinary(1700) NOT NULL DEFAULT '' AFTER `role_id`;

#跨服一元抢购、拓展邮件虚拟物品字段大小
ALTER TABLE `worldstatus2` ADD COLUMN `cross_rand_activity_cloud_purchase_data`  varbinary(30720) NOT NULL DEFAULT '' AFTER `wedding_data`;
ALTER TABLE `role_attr_detail6` MODIFY COLUMN `role_cross_rand_activity_data`  varbinary(1024) NOT NULL  DEFAULT '' AFTER `huguozhili`;
ALTER TABLE `mail` MODIFY COLUMN `virtual_item_data`  varbinary(256) NOT NULL DEFAULT '' AFTER `item_param3`;
ALTER TABLE `systemmail` MODIFY COLUMN `virtual_item_data`  varbinary(256) NOT NULL DEFAULT '' AFTER `item_param3`;

#2018-9-3
#增加role detail 7 表
CREATE TABLE `role_attr_detail7`  (
  `role_attr_detail7_id` int(11) NOT NULL AUTO_INCREMENT,
  `role_id` int(11) NOT NULL,
  `mask_data` varbinary(512) NOT NULL DEFAULT '',
  `xianbao_data` varbinary(512) NOT NULL DEFAULT '',
  `lingzhu_data` varbinary(512) NOT NULL DEFAULT '',
  `tianshenhuti_data` varbinary(512) NOT NULL DEFAULT '',
  PRIMARY KEY (`role_attr_detail7_id`) USING BTREE,
  KEY `role_id_idx`(`role_id`) USING BTREE
) ENGINE = InnoDB CHARACTER SET = utf8 COLLATE = utf8_general_ci ROW_FORMAT = Compact;
insert into role_attr_detail7(role_attr_detail7_id, role_id) select role_attr_detail6_id, role_id from role_attr_detail6 where role_id != 0;
# 扩展world status common_data字段
ALTER TABLE `worldstatus` MODIFY COLUMN `common_data` varbinary(5120) NOT NULL DEFAULT '' AFTER `xianmengzhan_mengzhu_id`;
# 增加掉落日志记录
ALTER TABLE `worldstatus2` ADD COLUMN `drop_log_list_data` varbinary(5120) NOT NULL AFTER `cross_rand_activity_cloud_purchase_data`;
ALTER TABLE `worldstatus2` MODIFY COLUMN `drop_log_list_data` varbinary(8192) NOT NULL AFTER `cross_rand_activity_cloud_purchase_data`;
UPDATE worldstatus2 SET drop_log_list_data = '';

#增加动态战力调整
ALTER TABLE `role_attr_detail7`
	ADD COLUMN `cross_global_data` VARBINARY(1024) NOT NULL AFTER `tianshenhuti_data`;

#仙女数据扩展
ALTER TABLE `role_attr_detail2` MODIFY COLUMN `xiannv_data` varbinary(2048) NOT NULL DEFAULT '' AFTER `maze_data`;

#仙盟数据扩展
 ALTER TABLE `guild` MODIFY COLUMN `common_data` varbinary(512) NOT NULL DEFAULT '' AFTER `active_degree`;
 
 #合并ug05 204311 svn版本
 ALTER TABLE `role_attr_detail7` ADD COLUMN `lingchong_data`  varbinary(512) NOT NULL AFTER `cross_global_data`;
ALTER TABLE `role_attr_detail7` ADD COLUMN `linggong_data`  varbinary(512) NOT NULL AFTER `lingchong_data`;
ALTER TABLE `role_attr_detail7` ADD COLUMN `lingqi_data`  varbinary(512) NOT NULL AFTER `linggong_data`;

ALTER TABLE `role_attr_detail7` ADD COLUMN `upgrade_card_buy_data` varbinary(256) NOT NULL AFTER `lingqi_data`;
ALTER TABLE `role_attr_detail7` ADD COLUMN `dressing_room_data` VARBINARY(1024) NOT NULL AFTER `upgrade_card_buy_data`;
ALTER TABLE `role_attr_detail7` ADD COLUMN `add_attr_item_data` VARBINARY(1024) NOT NULL AFTER `dressing_room_data`;
ALTER TABLE `role_attr_detail7` ADD COLUMN `recent_single_chat_vip` varbinary(1024) NOT NULL AFTER `add_attr_item_data`;

#新增仙尊卡数据
ALTER TABLE `role_attr_detail7` ADD COLUMN `xianzunka_data`  varbinary(128) NOT NULL AFTER `recent_single_chat_vip`;

#新增角色表8
CREATE TABLE `role_attr_detail8` (
`role_attr_detail8_id`  int(11) NOT NULL AUTO_INCREMENT ,
`role_id`  int(11) NOT NULL ,
`red_equip_collect_data`  varbinary(51200) NOT NULL ,
PRIMARY KEY (`role_attr_detail8_id`)
)
ENGINE=InnoDB
DEFAULT CHARACTER SET=utf8 COLLATE=utf8_general_ci
ROW_FORMAT=Compact;
INSERT into role_attr_detail8 (role_id) (select role_id from role where role_id > 0);

#增加随机活动数据2存储
ALTER TABLE `worldstatus2` ADD COLUMN `rand_activity_data2`  varbinary(12800) NOT NULL AFTER `drop_log_list_data`;

#修改角色属性活动数据字段大小
ALTER TABLE `role_attr_detail` MODIFY COLUMN `roleactivity_data`  varbinary(16384) NOT NULL DEFAULT '' AFTER `husongtask_data`;

#扩展神州六器
ALTER TABLE `role_attr_detail5`
	CHANGE COLUMN `shenzhou_weapon_data` `shenzhou_weapon_data` VARBINARY(2500) NOT NULL AFTER `jingling_guanghuan`;

#小恶魔
ALTER TABLE `role_attr_detail8` ADD COLUMN `imp_guard_data`  varbinary(64) NOT NULL AFTER `red_equip_collect_data`;

#猎命数据转移 修改名将数据段大小
ALTER TABLE `role_attr_detail6` MODIFY COLUMN `greate_soldier_data`  varbinary(6144) NOT NULL AFTER `shizhuang_extend_data`;
ALTER TABLE `role_attr_detail8` ADD COLUMN `new_lieming_data`  varbinary(512) NOT NULL AFTER `imp_guard_data`;

#2018-10-31
ALTER TABLE `globalrole` ADD COLUMN `common_data_global_data` varbinary(1024) NOT NULL AFTER `qingyuan_global_data`;

#特殊宝石
ALTER TABLE `role_attr_detail8` ADD COLUMN `special_stone_data`  varbinary(512) NOT NULL AFTER `new_lieming_data`;

#表8增加role_id索引
CREATE INDEX `role_id_idx` ON `role_attr_detail8`(`role_id`) USING BTREE ;

#增加表9
CREATE TABLE `role_attr_detail9` (
  `role_attr_detail9_id` int(11) NOT NULL AUTO_INCREMENT,
  `role_id` int(11) NOT NULL,
  `orange_equip_collect_data` varbinary(51200) NOT NULL DEFAULT '',
  PRIMARY KEY (`role_attr_detail9_id`),
  KEY `role_id_idx` (`role_id`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8 ROW_FORMAT=COMPACT;

INSERT INTO role_attr_detail9(role_id) SELECT role_id FROM role WHERE role_id > 0;