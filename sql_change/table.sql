
/*!40101 SET @OLD_CHARACTER_SET_CLIENT=@@CHARACTER_SET_CLIENT */;
/*!40101 SET @OLD_CHARACTER_SET_RESULTS=@@CHARACTER_SET_RESULTS */;
/*!40101 SET @OLD_COLLATION_CONNECTION=@@COLLATION_CONNECTION */;
/*!40101 SET NAMES utf8 */;
/*!40103 SET @OLD_TIME_ZONE=@@TIME_ZONE */;
/*!40103 SET TIME_ZONE='+00:00' */;
/*!40014 SET @OLD_UNIQUE_CHECKS=@@UNIQUE_CHECKS, UNIQUE_CHECKS=0 */;
/*!40014 SET @OLD_FOREIGN_KEY_CHECKS=@@FOREIGN_KEY_CHECKS, FOREIGN_KEY_CHECKS=0 */;
/*!40101 SET @OLD_SQL_MODE=@@SQL_MODE, SQL_MODE='NO_AUTO_VALUE_ON_ZERO' */;
/*!40111 SET @OLD_SQL_NOTES=@@SQL_NOTES, SQL_NOTES=0 */;
DROP TABLE IF EXISTS `accountgold`;
/*!40101 SET @saved_cs_client     = @@character_set_client */;
/*!40101 SET character_set_client = utf8 */;
CREATE TABLE `accountgold` (
  `accountgold_id` bigint(20) NOT NULL AUTO_INCREMENT,
  `plat_user_name` varbinary(64) NOT NULL DEFAULT '',
  `role_id` int(11) NOT NULL DEFAULT '0',
  `gold` bigint(20) NOT NULL DEFAULT '0',
  `gold_history` bigint(20) NOT NULL DEFAULT '0',
  `last_get_gold_time` bigint(20) NOT NULL DEFAULT '0',
  `authority_type` int(11) NOT NULL DEFAULT '0',
  PRIMARY KEY (`accountgold_id`),
  UNIQUE KEY `role_id_INX` (`role_id`) USING BTREE,
  KEY `plat_user_id_INX` (`plat_user_name`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8;
/*!40101 SET character_set_client = @saved_cs_client */;
DROP TABLE IF EXISTS `accountidentity`;
/*!40101 SET @saved_cs_client     = @@character_set_client */;
/*!40101 SET character_set_client = utf8 */;
CREATE TABLE `accountidentity` (
  `idAccountIdentity` int(11) NOT NULL AUTO_INCREMENT,
  `plat_user_name` varbinary(64) NOT NULL DEFAULT '' COMMENT '平台名',
  `name` varbinary(20) NOT NULL DEFAULT '' COMMENT '姓名',
  `identity_num` varchar(20) NOT NULL DEFAULT '' COMMENT '身份证号',
  PRIMARY KEY (`idAccountIdentity`),
  KEY `id_index` (`identity_num`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8;
/*!40101 SET character_set_client = @saved_cs_client */;
DROP TABLE IF EXISTS `black_lists`;
/*!40101 SET @saved_cs_client     = @@character_set_client */;
/*!40101 SET character_set_client = utf8 */;
CREATE TABLE `black_lists` (
  `idblack` bigint(20) NOT NULL AUTO_INCREMENT,
  `role_id` int(11) NOT NULL DEFAULT '0' COMMENT '??ɫ????',
  `black_index` int(11) NOT NULL,
  `FOR_INDEX` bigint(20) NOT NULL DEFAULT '0' COMMENT 'ע???????ֶΣ??????ֶ??ǽ?role_id??index(?±?)ѹ????int64??',
  `black_uid` int(11) NOT NULL DEFAULT '0' COMMENT '??????id',
  `black_name` varbinary(32) NOT NULL DEFAULT '0' COMMENT '????',
  `sex` tinyint(4) NOT NULL DEFAULT '0',
  `prof` int(11) NOT NULL DEFAULT '0',
  PRIMARY KEY (`idblack`),
  KEY `ROLE_ID_INDEX` (`role_id`) USING BTREE,
  KEY `role_b_index` (`FOR_INDEX`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8 ROW_FORMAT=DYNAMIC;
/*!40101 SET character_set_client = @saved_cs_client */;
DROP TABLE IF EXISTS `camp`;
/*!40101 SET @saved_cs_client     = @@character_set_client */;
/*!40101 SET character_set_client = utf8 */;
CREATE TABLE `camp` (
  `idcamp` int(11) NOT NULL AUTO_INCREMENT,
  `camp_type` int(11) NOT NULL DEFAULT '0',
  `role_count` int(11) NOT NULL DEFAULT '0',
  `guild_count` int(11) NOT NULL DEFAULT '0',
  `rich_level` int(11) NOT NULL DEFAULT '0' COMMENT '矿藏富裕度',
  `earnings_end_time1` bigint(20) NOT NULL DEFAULT '0',
  `earnings1` int(11) NOT NULL DEFAULT '0',
  `earnings_end_time2` bigint(20) NOT NULL DEFAULT '0',
  `earnings2` int(11) NOT NULL DEFAULT '0',
  `total_capability` bigint(20) NOT NULL DEFAULT '0',
  PRIMARY KEY (`idcamp`),
  KEY `CAMP_TYPE_INDEX` (`camp_type`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8;
/*!40101 SET character_set_client = @saved_cs_client */;
DROP TABLE IF EXISTS `challengeruser`;
/*!40101 SET @saved_cs_client     = @@character_set_client */;
/*!40101 SET character_set_client = utf8 */;
CREATE TABLE `challengeruser` (
  `challenger_user_id` bigint(20) NOT NULL AUTO_INCREMENT,
  `role_id` int(11) NOT NULL DEFAULT '0',
  `rankpos` int(11) NOT NULL DEFAULT '0',
  `challenge_user_data` varbinary(2048) NOT NULL DEFAULT '',
  `common_data` varbinary(256) NOT NULL DEFAULT '',
  `report_info_data` varbinary(2048) NOT NULL DEFAULT '',
  PRIMARY KEY (`challenger_user_id`),
  KEY `rankpos_inx` (`rankpos`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8;
/*!40101 SET character_set_client = @saved_cs_client */;
DROP TABLE IF EXISTS `command`;
/*!40101 SET @saved_cs_client     = @@character_set_client */;
/*!40101 SET character_set_client = utf8 */;
CREATE TABLE `command` (
  `idcommand` int(11) NOT NULL AUTO_INCREMENT,
  `creator` varbinary(64) NOT NULL DEFAULT '' COMMENT '命令创建者',
  `createtime` bigint(20) NOT NULL DEFAULT '0' COMMENT '创建时间',
  `type` tinyint(4) NOT NULL DEFAULT '0' COMMENT '命令类型，1登录服务器处理的命令,2全局服务器处理的命令,3游戏服务器（备用）',
  `cmd` varbinary(256) NOT NULL DEFAULT '' COMMENT '命令内容',
  `confirmtime` bigint(20) NOT NULL DEFAULT '0' COMMENT '确认时间，即各服务器取命令的时间',
  PRIMARY KEY (`idcommand`),
  KEY `confirmindex` (`confirmtime`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8;
/*!40101 SET character_set_client = @saved_cs_client */;
DROP TABLE IF EXISTS `cross_personrank`;
/*!40101 SET @saved_cs_client     = @@character_set_client */;
/*!40101 SET character_set_client = utf8 */;
CREATE TABLE `cross_personrank` (
  `idcrosspersonrank` bigint(20) NOT NULL AUTO_INCREMENT,
  `rank_index` int(11) NOT NULL DEFAULT '-1',
  `uuid` bigint(20) NOT NULL DEFAULT '0',
  `user_name` varbinary(32) NOT NULL DEFAULT '',
  `role_sex` int(11) NOT NULL DEFAULT '0',
  `role_prof` int(11) NOT NULL DEFAULT '0',
  `role_camp` int(11) NOT NULL DEFAULT '0',
  `role_exp` bigint(20) NOT NULL DEFAULT '0',
  `role_level` int(11) NOT NULL DEFAULT '0',
  `rank_type` int(11) NOT NULL DEFAULT '0',
  `rank_value` bigint(20) NOT NULL DEFAULT '0',
  `record_index` int(11) NOT NULL DEFAULT '0',
  `flexible_ll` bigint(20) NOT NULL DEFAULT '0',
  `flexible_name` varbinary(32) NOT NULL DEFAULT '0',
  PRIMARY KEY (`idcrosspersonrank`),
  KEY `rank_index_index` (`rank_index`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8;
/*!40101 SET character_set_client = @saved_cs_client */;
DROP TABLE IF EXISTS `crossrecord`;
/*!40101 SET @saved_cs_client     = @@character_set_client */;
/*!40101 SET character_set_client = utf8 */;
CREATE TABLE `crossrecord` (
  `idcrossrecord` bigint(20) NOT NULL AUTO_INCREMENT,
  `role_id` int(11) NOT NULL DEFAULT '0',
  `role_name` varbinary(32) NOT NULL DEFAULT '',
  `level` int(11) NOT NULL DEFAULT '0',
  `sex` tinyint(4) NOT NULL DEFAULT '0',
  `prof` tinyint(4) NOT NULL DEFAULT '0',
  `camp` tinyint(4) NOT NULL DEFAULT '0',
  `record_data` varbinary(512) NOT NULL DEFAULT '',
  PRIMARY KEY (`idcrossrecord`),
  KEY `CROSS_RECORD_INDEX` (`role_id`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8;
/*!40101 SET character_set_client = @saved_cs_client */;
DROP TABLE IF EXISTS `crossstatus`;
/*!40101 SET @saved_cs_client     = @@character_set_client */;
/*!40101 SET character_set_client = utf8 */;
CREATE TABLE `crossstatus` (
  `idcrossstatus` bigint(20) NOT NULL AUTO_INCREMENT,
  `FOR_INDEX` bigint(20) NOT NULL DEFAULT '0',
  `last_update_dayid` int(11) NOT NULL DEFAULT '0',
  `cross_person_rank_title_data` varbinary(8192) NOT NULL DEFAULT '',
  PRIMARY KEY (`idcrossstatus`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8;
/*!40101 SET character_set_client = @saved_cs_client */;
DROP TABLE IF EXISTS `dailyfind`;
/*!40101 SET @saved_cs_client     = @@character_set_client */;
/*!40101 SET character_set_client = utf8 */;
CREATE TABLE `dailyfind` (
  `iddailyfind` bigint(20) NOT NULL AUTO_INCREMENT,
  `role_id` int(11) NOT NULL DEFAULT '0',
  `FOR_INDEX` bigint(20) NOT NULL DEFAULT '0',
  `find_time` int(11) NOT NULL DEFAULT '0',
  `role_level` int(11) NOT NULL DEFAULT '0',
  `find_index` int(11) NOT NULL DEFAULT '0',
  `param` int(11) NOT NULL DEFAULT '0',
  `param1` bigint(20) NOT NULL DEFAULT '0',
  `find_count` int(11) NOT NULL,
  PRIMARY KEY (`iddailyfind`),
  KEY `ROLE_ID_INDEX` (`role_id`) USING BTREE,
  KEY `DAILY_FIND_INDEX` (`FOR_INDEX`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8;
/*!40101 SET character_set_client = @saved_cs_client */;
DROP TABLE IF EXISTS `enemy`;
/*!40101 SET @saved_cs_client     = @@character_set_client */;
/*!40101 SET character_set_client = utf8 */;
CREATE TABLE `enemy` (
  `idenemy` bigint(20) NOT NULL AUTO_INCREMENT COMMENT '主键',
  `role_id` int(11) NOT NULL DEFAULT '0' COMMENT '角色ID',
  `FOR_INDEX` bigint(20) NOT NULL DEFAULT '0' COMMENT '这个字段是将role_id，inde(下标)压缩到int64中',
  `enemy_uid` int(11) NOT NULL DEFAULT '0' COMMENT '敌人的角色id',
  `kill_count` int(11) NOT NULL DEFAULT '0' COMMENT '被敌人杀死的次数',
  `last_kill_time` bigint(20) NOT NULL DEFAULT '0' COMMENT '被敌人杀死的最后时间',
  `enemy_index` int(11) NOT NULL DEFAULT '0',
  PRIMARY KEY (`idenemy`),
  KEY `ROLE_ID_INDEX` (`role_id`) USING BTREE,
  KEY `ROLE_EM_INDEX` (`FOR_INDEX`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8;
/*!40101 SET character_set_client = @saved_cs_client */;
DROP TABLE IF EXISTS `fishpool`;
/*!40101 SET @saved_cs_client     = @@character_set_client */;
/*!40101 SET character_set_client = utf8 */;
CREATE TABLE `fishpool` (
  `idfishpool` bigint(20) NOT NULL AUTO_INCREMENT,
  `fish_role_id` int(11) NOT NULL DEFAULT '0',
  `common_data` varbinary(4096) NOT NULL DEFAULT '',
  `raise_fish_data` varbinary(2048) NOT NULL DEFAULT '',
  `today_raise_record` varbinary(512) NOT NULL DEFAULT '',
  PRIMARY KEY (`idfishpool`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8;
/*!40101 SET character_set_client = @saved_cs_client */;
DROP TABLE IF EXISTS `friends`;
/*!40101 SET @saved_cs_client     = @@character_set_client */;
/*!40101 SET character_set_client = utf8 */;
CREATE TABLE `friends` (
  `idfriend` bigint(20) NOT NULL AUTO_INCREMENT,
  `role_id` int(11) NOT NULL DEFAULT '0' COMMENT '角色ｉｄ',
  `FOR_INDEX` bigint(20) NOT NULL DEFAULT '0' COMMENT '注意这个字段，这个字段是将role_id、index(下标)压缩到int64中',
  `friend_uid` int(11) NOT NULL DEFAULT '0' COMMENT '好友ｉｄ',
  `intimacy` int(11) NOT NULL DEFAULT '0' COMMENT '亲密度',
  `team_today_intimacy` int(11) NOT NULL DEFAULT '0',
  `friend_index` int(11) NOT NULL DEFAULT '0',
  `gift_count` int(11) NOT NULL DEFAULT '0',
  PRIMARY KEY (`idfriend`),
  KEY `role_f_index` (`FOR_INDEX`) USING BTREE,
  KEY `ROLE_ID_INDEX` (`role_id`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8;
/*!40101 SET character_set_client = @saved_cs_client */;
DROP TABLE IF EXISTS `globalrole`;
/*!40101 SET @saved_cs_client     = @@character_set_client */;
/*!40101 SET character_set_client = utf8 */;
CREATE TABLE `globalrole` (
  `id_globalrole` bigint(20) NOT NULL AUTO_INCREMENT,
  `role_id` int(11) NOT NULL DEFAULT '0',
  `little_pet_data` varbinary(50000) NOT NULL DEFAULT '',
  `love_tree_data` varbinary(128) NOT NULL DEFAULT '',
  `love_contract_data` varbinary(5000) NOT NULL DEFAULT '',
  `jing_ling_home_data` varbinary(2048) NOT NULL DEFAULT '',
  `role_fighting_data` varbinary(4096) NOT NULL DEFAULT '',
  `qingyuan_global_data` varbinary(2048) NOT NULL DEFAULT '',
  `common_data_global_data` varbinary(1024) NOT NULL,
  PRIMARY KEY (`id_globalrole`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8;
/*!40101 SET character_set_client = @saved_cs_client */;
DROP TABLE IF EXISTS `guild`;
/*!40101 SET @saved_cs_client     = @@character_set_client */;
/*!40101 SET character_set_client = utf8 */;
CREATE TABLE `guild` (
  `guild_id_inc` bigint(20) NOT NULL AUTO_INCREMENT,
  `guild_id` int(11) NOT NULL DEFAULT '0',
  `guild_name` varbinary(32) NOT NULL DEFAULT '',
  `create_time` bigint(20) NOT NULL DEFAULT '0',
  `guild_level` int(11) NOT NULL DEFAULT '0',
  `guild_exp` int(11) NOT NULL DEFAULT '0',
  `camp` int(11) NOT NULL DEFAULT '0',
  `notice` varbinary(256) NOT NULL DEFAULT '',
  `last_update_dayid` bigint(20) NOT NULL DEFAULT '0',
  `warning_dismiss_days` int(11) NOT NULL DEFAULT '0',
  `applyfor_setup` int(11) NOT NULL DEFAULT '0',
  `last_active_time` bigint(20) NOT NULL DEFAULT '0',
  `auto_kickout_setup` int(11) NOT NULL DEFAULT '0',
  `guild_max_capability` int(11) NOT NULL DEFAULT '0',
  `applyfor_need_capability` int(11) NOT NULL DEFAULT '0',
  `applyfor_need_level` int(11) NOT NULL DEFAULT '0',
  `last_uplevel_timestamp` bigint(20) NOT NULL DEFAULT '0',
  `callin_times` int(11) NOT NULL DEFAULT '0',
  `today_monster_finish_seq` int(11) NOT NULL DEFAULT '0',
  `today_monster_finish_username` varbinary(32) NOT NULL DEFAULT '',
  `active_degree` int(11) NOT NULL DEFAULT '0',
  `common_data` varbinary(512) NOT NULL DEFAULT '',
  `boss_list` varbinary(2048) NOT NULL,
  `storge` varbinary(24000) NOT NULL,
  PRIMARY KEY (`guild_id_inc`),
  KEY `GUILD_ID_INDEX` (`guild_id`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8;
/*!40101 SET character_set_client = @saved_cs_client */;
DROP TABLE IF EXISTS `guildapplyfor`;
/*!40101 SET @saved_cs_client     = @@character_set_client */;
/*!40101 SET character_set_client = utf8 */;
CREATE TABLE `guildapplyfor` (
  `idguildapplyfor` bigint(20) NOT NULL AUTO_INCREMENT,
  `guild_id` int(11) NOT NULL DEFAULT '0',
  `apply_for_index` int(11) NOT NULL DEFAULT '0',
  `FOR_INDEX` bigint(20) NOT NULL DEFAULT '0',
  `uid` int(11) NOT NULL DEFAULT '0',
  `applyfor_time` bigint(20) NOT NULL DEFAULT '0',
  PRIMARY KEY (`idguildapplyfor`),
  KEY `GUILD_ID_INDEX` (`guild_id`) USING BTREE,
  KEY `GUILD_FOR_INDEX` (`FOR_INDEX`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8;
/*!40101 SET character_set_client = @saved_cs_client */;
DROP TABLE IF EXISTS `guildevent`;
/*!40101 SET @saved_cs_client     = @@character_set_client */;
/*!40101 SET character_set_client = utf8 */;
CREATE TABLE `guildevent` (
  `idguildevent` bigint(20) NOT NULL AUTO_INCREMENT,
  `guild_id` int(11) NOT NULL DEFAULT '0',
  `event_index` int(11) NOT NULL DEFAULT '0',
  `FOR_INDEX` bigint(20) NOT NULL DEFAULT '0',
  `event_type` int(11) NOT NULL DEFAULT '0',
  `event_owner` varbinary(32) NOT NULL DEFAULT '',
  `event_owner_post` int(11) NOT NULL DEFAULT '0',
  `event_time` bigint(20) NOT NULL DEFAULT '0',
  `big_event` int(11) NOT NULL DEFAULT '0',
  `cannot_remove` int(11) NOT NULL DEFAULT '0',
  `param0` int(11) NOT NULL DEFAULT '0',
  `param1` int(11) NOT NULL DEFAULT '0',
  `param2` int(11) NOT NULL DEFAULT '0',
  `param3` int(11) NOT NULL DEFAULT '0',
  `sparam0` varbinary(32) NOT NULL DEFAULT '',
  PRIMARY KEY (`idguildevent`),
  KEY `GUILD_ID_INDEX` (`guild_id`) USING BTREE,
  KEY `GUILD_FOR_INDEX` (`FOR_INDEX`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8;
/*!40101 SET character_set_client = @saved_cs_client */;
DROP TABLE IF EXISTS `guildmember`;
/*!40101 SET @saved_cs_client     = @@character_set_client */;
/*!40101 SET character_set_client = utf8 */;
CREATE TABLE `guildmember` (
  `idguildmember` bigint(20) NOT NULL AUTO_INCREMENT,
  `guild_id` int(11) NOT NULL DEFAULT '0',
  `member_index` int(11) NOT NULL DEFAULT '0',
  `FOR_INDEX` bigint(20) NOT NULL DEFAULT '0',
  `uid` int(11) NOT NULL DEFAULT '0',
  `post` int(11) NOT NULL DEFAULT '0',
  `gongxian` int(11) NOT NULL DEFAULT '0',
  `total_gongxian` int(11) NOT NULL DEFAULT '0',
  `join_time` bigint(20) NOT NULL DEFAULT '0',
  `last_login_time` bigint(20) NOT NULL DEFAULT '0',
  `lucky_color` int(11) NOT NULL DEFAULT '0',
  `today_guild_pao_saizi_times` int(11) NOT NULL DEFAULT '0',
  `today_last_guild_pao_saizi_time` bigint(20) NOT NULL DEFAULT '0',
  `today_guild_saizi_score` int(11) NOT NULL DEFAULT '0',
  `maze_layer` int(11) NOT NULL DEFAULT '0',
  `maze_complete_time` bigint(20) NOT NULL DEFAULT '0',
  `common_data` varbinary(256) NOT NULL,
  PRIMARY KEY (`idguildmember`),
  KEY `GUILD_ID_INDEX` (`guild_id`) USING BTREE,
  KEY `GUILD_FOR_INDEX` (`FOR_INDEX`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8;
/*!40101 SET character_set_client = @saved_cs_client */;
DROP TABLE IF EXISTS `hotkey`;
/*!40101 SET @saved_cs_client     = @@character_set_client */;
/*!40101 SET character_set_client = utf8 */;
CREATE TABLE `hotkey` (
  `hotkey_id` bigint(20) NOT NULL AUTO_INCREMENT COMMENT '主键',
  `role_id` int(11) NOT NULL DEFAULT '0' COMMENT '任务id',
  `hotkey_index` int(11) NOT NULL DEFAULT '0' COMMENT '快捷键下标',
  `FOR_INDEX` bigint(20) NOT NULL DEFAULT '0',
  `hotkey_item_type` tinyint(4) NOT NULL DEFAULT '0' COMMENT '快捷键类型',
  `hotkey_item_id` int(11) NOT NULL DEFAULT '0' COMMENT '快捷键指向物品id',
  PRIMARY KEY (`hotkey_id`),
  KEY `role_hk_index` (`FOR_INDEX`) USING BTREE,
  KEY `ROLE_ID_INDEX` (`role_id`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8;
/*!40101 SET character_set_client = @saved_cs_client */;
DROP TABLE IF EXISTS `itemlist`;
/*!40101 SET @saved_cs_client     = @@character_set_client */;
/*!40101 SET character_set_client = utf8 */;
CREATE TABLE `itemlist` (
  `iditemlist` bigint(20) NOT NULL AUTO_INCREMENT,
  `role_id` int(11) NOT NULL DEFAULT '0' COMMENT '角色id',
  `itemlist_index` int(11) NOT NULL DEFAULT '0' COMMENT '背包格子索引',
  `FOR_INDEX` bigint(20) NOT NULL DEFAULT '0',
  `item_id` int(11) NOT NULL DEFAULT '0' COMMENT '物品id',
  `is_bind` tinyint(4) NOT NULL DEFAULT '0',
  `num` int(11) NOT NULL DEFAULT '0' COMMENT '物品数量',
  `invalid_time` bigint(20) NOT NULL DEFAULT '0' COMMENT '失效时间',
  `gold_price` int(11) NOT NULL DEFAULT '0' COMMENT '元宝净值',
  `param` varbinary(1024) NOT NULL DEFAULT '' COMMENT '物品参数',
  PRIMARY KEY (`iditemlist`),
  KEY `ROLE_ID_INDEX` (`role_id`) USING BTREE,
  KEY `rold_knapsack_index` (`FOR_INDEX`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8;
/*!40101 SET character_set_client = @saved_cs_client */;
DROP TABLE IF EXISTS `login`;
/*!40101 SET @saved_cs_client     = @@character_set_client */;
/*!40101 SET character_set_client = utf8 */;
CREATE TABLE `login` (
  `login_id` bigint(20) NOT NULL AUTO_INCREMENT COMMENT '登录ID',
  `plat_user_name` varbinary(64) NOT NULL DEFAULT '' COMMENT '平台用户账号',
  `db_index` int(11) NOT NULL DEFAULT '0',
  `role_id_1` int(11) NOT NULL DEFAULT '0' COMMENT '角色id',
  `role_id_2` int(11) NOT NULL DEFAULT '0',
  `role_id_3` int(11) NOT NULL DEFAULT '0',
  `lastlogintime` bigint(20) NOT NULL DEFAULT '0' COMMENT '最后登录时间\n',
  `createtime` bigint(20) NOT NULL DEFAULT '0' COMMENT '帐号创建时间',
  `forbidtime` bigint(20) NOT NULL DEFAULT '0' COMMENT '封号时间',
  `is_anti_wallow` tinyint(4) NOT NULL DEFAULT '0' COMMENT '是否通过防沉迷，0为未通过',
  PRIMARY KEY (`login_id`),
  KEY `plat_user_id_INX` (`plat_user_name`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8;
/*!40101 SET character_set_client = @saved_cs_client */;
DROP TABLE IF EXISTS `mail`;
/*!40101 SET @saved_cs_client     = @@character_set_client */;
/*!40101 SET character_set_client = utf8 */;
CREATE TABLE `mail` (
  `idmail` bigint(20) NOT NULL AUTO_INCREMENT,
  `uid` int(11) NOT NULL DEFAULT '0',
  `mail_index` int(11) NOT NULL DEFAULT '0',
  `FOR_INDEX` bigint(20) NOT NULL DEFAULT '0',
  `sender_uid` int(11) NOT NULL DEFAULT '0' COMMENT '发信人ID',
  `sender_name` varbinary(32) NOT NULL DEFAULT '' COMMENT '发信人名字',
  `recv_time` bigint(20) NOT NULL DEFAULT '0' COMMENT '收到邮件时间',
  `kind` int(11) NOT NULL DEFAULT '0',
  `is_read` int(11) NOT NULL DEFAULT '0' COMMENT '是否已读',
  `is_lock` int(11) NOT NULL DEFAULT '0' COMMENT '是否加锁',
  `coin` int(11) NOT NULL DEFAULT '0',
  `coin_bind` int(11) NOT NULL DEFAULT '0',
  `gold` int(11) NOT NULL DEFAULT '0',
  `gold_bind` int(11) NOT NULL DEFAULT '0',
  `subject` varbinary(128) NOT NULL DEFAULT '' COMMENT '邮件主题',
  `content` varbinary(512) NOT NULL DEFAULT '' COMMENT '邮件内容',
  `item_id1` int(11) NOT NULL DEFAULT '0' COMMENT '物品ID1',
  `item_is_bind1` tinyint(4) NOT NULL DEFAULT '0',
  `item_num1` int(11) NOT NULL DEFAULT '0' COMMENT '物品数量',
  `item_invalid_time1` bigint(20) NOT NULL DEFAULT '0' COMMENT '物品失效时间',
  `item_param1` varbinary(1024) NOT NULL DEFAULT '' COMMENT '物品参数',
  `item_id2` int(11) NOT NULL DEFAULT '0',
  `item_is_bind2` tinyint(4) NOT NULL DEFAULT '0',
  `item_num2` int(11) NOT NULL DEFAULT '0',
  `item_invalid_time2` bigint(20) NOT NULL DEFAULT '0',
  `item_param2` varbinary(1024) NOT NULL DEFAULT '',
  `item_id3` int(11) NOT NULL DEFAULT '0',
  `item_is_bind3` tinyint(4) NOT NULL DEFAULT '0',
  `item_num3` int(11) NOT NULL DEFAULT '0',
  `item_invalid_time3` bigint(20) NOT NULL DEFAULT '0',
  `item_param3` varbinary(1024) NOT NULL DEFAULT '',
  `virtual_item_data` varbinary(256) NOT NULL DEFAULT '',
  PRIMARY KEY (`idmail`),
  KEY `role_id_index` (`uid`) USING BTREE,
  KEY `for_index_index` (`FOR_INDEX`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8;
/*!40101 SET character_set_client = @saved_cs_client */;
DROP TABLE IF EXISTS `offlineregister`;
/*!40101 SET @saved_cs_client     = @@character_set_client */;
/*!40101 SET character_set_client = utf8 */;
CREATE TABLE `offlineregister` (
  `idofflineregister` bigint(20) NOT NULL AUTO_INCREMENT,
  `role_id` int(11) NOT NULL DEFAULT '0',
  `last_divorce_time` int(11) NOT NULL DEFAULT '0',
  `increase_charm` int(11) NOT NULL DEFAULT '0',
  `chongzhi_cmd_flag` int(11) NOT NULL DEFAULT '0',
  `red_paper_consume_gold` int(11) NOT NULL DEFAULT '0',
  `red_paper_lucky_value` int(11) NOT NULL DEFAULT '0',
  `space_cai_conut` int(11) NOT NULL DEFAULT '0',
  `space_gift_count` int(11) NOT NULL DEFAULT '0',
  `qingyuan_bless_days` int(11) DEFAULT NULL,
  `guild_box_info` varbinary(512) NOT NULL DEFAULT '',
  PRIMARY KEY (`idofflineregister`),
  KEY `ROLE_ID_INDEX` (`role_id`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8;
/*!40101 SET character_set_client = @saved_cs_client */;
DROP TABLE IF EXISTS `personrank`;
/*!40101 SET @saved_cs_client     = @@character_set_client */;
/*!40101 SET character_set_client = utf8 */;
CREATE TABLE `personrank` (
  `idpersonrank` bigint(20) NOT NULL AUTO_INCREMENT,
  `rank_index` int(11) NOT NULL DEFAULT '-1',
  `uid` int(11) NOT NULL DEFAULT '0',
  `user_name` varbinary(32) NOT NULL DEFAULT '',
  `flexible_name` varbinary(32) NOT NULL DEFAULT '',
  `role_sex` int(11) NOT NULL DEFAULT '0',
  `role_prof` int(11) NOT NULL DEFAULT '0',
  `role_camp` int(11) NOT NULL DEFAULT '0',
  `role_vip_level` int(11) NOT NULL DEFAULT '0',
  `role_exp` bigint(20) NOT NULL DEFAULT '0',
  `role_level` int(11) NOT NULL DEFAULT '0',
  `rank_type` int(11) NOT NULL DEFAULT '0',
  `rank_value` bigint(20) NOT NULL DEFAULT '0',
  `record_index` int(11) NOT NULL DEFAULT '0',
  `flexible_int` int(11) NOT NULL DEFAULT '0',
  `flexible_ll` bigint(20) NOT NULL DEFAULT '0',
  `authority_type` tinyint(4) NOT NULL,
  PRIMARY KEY (`idpersonrank`),
  KEY `rank_index_index` (`rank_index`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8;
/*!40101 SET character_set_client = @saved_cs_client */;
DROP TABLE IF EXISTS `publicnotice`;
/*!40101 SET @saved_cs_client     = @@character_set_client */;
/*!40101 SET character_set_client = utf8 */;
CREATE TABLE `publicnotice` (
  `idpublicnotice` int(11) NOT NULL AUTO_INCREMENT,
  `creator` varbinary(64) NOT NULL DEFAULT '' COMMENT '创建者',
  `createtime` bigint(20) NOT NULL DEFAULT '0' COMMENT '创建时间',
  `begin_send_time` bigint(20) NOT NULL DEFAULT '0' COMMENT '开始发送时间',
  `send_interval` bigint(20) NOT NULL DEFAULT '0' COMMENT '发送间隔',
  `end_send_time` bigint(20) NOT NULL DEFAULT '0' COMMENT '结束时间',
  `next_send_time` bigint(20) NOT NULL DEFAULT '0' COMMENT '下次发送时间',
  `content` varbinary(512) NOT NULL DEFAULT '' COMMENT '公告内容,暂定５１２字节，如果以后有需要的话直接加长就行了，只要不超过过２０００字节，程序里面保证不依赖此长度',
  `type` int(11) NOT NULL DEFAULT '0',
  `color` int(11) NOT NULL DEFAULT '0',
  `is_forbid` int(11) NOT NULL DEFAULT '0',
  `is_urgent` int(11) NOT NULL DEFAULT '0',
  PRIMARY KEY (`idpublicnotice`),
  KEY `time_index` (`end_send_time`,`next_send_time`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8;
/*!40101 SET character_set_client = @saved_cs_client */;
DROP TABLE IF EXISTS `publicsale`;
/*!40101 SET @saved_cs_client     = @@character_set_client */;
/*!40101 SET character_set_client = utf8 */;
CREATE TABLE `publicsale` (
  `idpublicsale` bigint(20) NOT NULL AUTO_INCREMENT,
  `seller_uid` int(11) NOT NULL DEFAULT '0' COMMENT '角色id',
  `seller_name` varchar(32) NOT NULL DEFAULT '' COMMENT '角色名',
  `sale_index` int(11) NOT NULL DEFAULT '0' COMMENT '上架序号',
  `FOR_INDEX` bigint(20) NOT NULL DEFAULT '0' COMMENT '串联索引',
  `item_id` int(11) NOT NULL DEFAULT '0' COMMENT '道具ID',
  `item_is_bind` tinyint(4) NOT NULL DEFAULT '0',
  `item_sale_type` int(11) NOT NULL DEFAULT '0',
  `item_num` int(11) NOT NULL DEFAULT '0' COMMENT '道具数量',
  `color` int(11) NOT NULL DEFAULT '0' COMMENT '颜色',
  `level` int(11) NOT NULL DEFAULT '0' COMMENT '等级',
  `prof` int(11) NOT NULL DEFAULT '0' COMMENT '职业要求',
  `equip_order` int(11) NOT NULL DEFAULT '0' COMMENT '装备阶数',
  `gold_price` int(11) NOT NULL DEFAULT '0',
  `sale_value` int(11) NOT NULL,
  `price_type` int(11) NOT NULL,
  `sale_item_type` int(11) NOT NULL,
  `sale_time` bigint(20) NOT NULL DEFAULT '0' COMMENT '上架时间',
  `due_time` bigint(20) NOT NULL DEFAULT '0' COMMENT '下架时间',
  `item_invalid_time` bigint(20) NOT NULL DEFAULT '0' COMMENT '物品失效时间',
  `item_param` varbinary(1024) NOT NULL DEFAULT '' COMMENT '物品参数',
  PRIMARY KEY (`idpublicsale`),
  KEY `ROLE_FOR_INDEX` (`FOR_INDEX`) USING BTREE,
  KEY `ROLE_ID_INDEX` (`seller_uid`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8;
/*!40101 SET character_set_client = @saved_cs_client */;
DROP TABLE IF EXISTS `role`;
/*!40101 SET @saved_cs_client     = @@character_set_client */;
/*!40101 SET character_set_client = utf8 */;
CREATE TABLE `role` (
  `role_inc_id` bigint(20) NOT NULL AUTO_INCREMENT,
  `role_id` int(11) NOT NULL DEFAULT '0',
  `role_name` varbinary(32) NOT NULL DEFAULT '',
  `avatar` tinyint(4) NOT NULL DEFAULT '0',
  `sex` tinyint(4) NOT NULL DEFAULT '0',
  `scene_id` int(11) NOT NULL DEFAULT '0',
  `last_scene_id` int(11) NOT NULL DEFAULT '0',
  `level` int(11) NOT NULL DEFAULT '0',
  `professional` int(11) NOT NULL DEFAULT '0',
  `create_time` bigint(20) NOT NULL DEFAULT '0',
  `online_time` int(11) NOT NULL DEFAULT '0',
  `is_online` tinyint(4) NOT NULL DEFAULT '0',
  `last_save_time` bigint(20) NOT NULL DEFAULT '0',
  `country` tinyint(4) NOT NULL DEFAULT '0',
  `is_chongzhi` tinyint(4) NOT NULL DEFAULT '0',
  `is_micro_pc` tinyint(4) NOT NULL DEFAULT '0',
  `plat_spid` int(11) NOT NULL DEFAULT '0',
  PRIMARY KEY (`role_inc_id`),
  KEY `role_name_INX` (`role_name`) USING BTREE,
  KEY `ROLE_ID_INX` (`role_id`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8;
/*!40101 SET character_set_client = @saved_cs_client */;
DROP TABLE IF EXISTS `role_attr_detail`;
/*!40101 SET @saved_cs_client     = @@character_set_client */;
/*!40101 SET character_set_client = utf8 */;
CREATE TABLE `role_attr_detail` (
  `role_attr_detail_id` int(11) NOT NULL AUTO_INCREMENT,
  `role_id` int(11) NOT NULL DEFAULT '0',
  `attr_data` varbinary(4096) NOT NULL DEFAULT '',
  `role_name` varbinary(32) NOT NULL DEFAULT '',
  `level` int(11) NOT NULL DEFAULT '0',
  `sex` tinyint(4) NOT NULL DEFAULT '0',
  `prof` tinyint(4) NOT NULL DEFAULT '0',
  `camp` tinyint(4) NOT NULL DEFAULT '0',
  `gold` bigint(20) NOT NULL DEFAULT '0',
  `gold_bind` bigint(20) NOT NULL DEFAULT '0',
  `coin` bigint(20) NOT NULL,
  `coin_bind` bigint(20) NOT NULL DEFAULT '0',
  `guild_id` int(11) NOT NULL DEFAULT '0',
  `avatar` tinyint(4) NOT NULL DEFAULT '0',
  `avatar_timestamp` bigint(20) NOT NULL DEFAULT '0',
  `vip_type` tinyint(4) NOT NULL DEFAULT '0',
  `evil` int(11) NOT NULL DEFAULT '0',
  `hp` int(11) NOT NULL DEFAULT '0',
  `max_hp` int(11) NOT NULL DEFAULT '0',
  `mp` int(11) NOT NULL DEFAULT '0',
  `max_mp` int(11) NOT NULL DEFAULT '0',
  `gongji` int(11) NOT NULL DEFAULT '0',
  `fangyu` int(11) NOT NULL DEFAULT '0',
  `mingzhong` int(11) NOT NULL DEFAULT '0',
  `shanbi` int(11) NOT NULL DEFAULT '0',
  `baoji` int(11) NOT NULL DEFAULT '0',
  `jianren` int(11) NOT NULL DEFAULT '0',
  `fujia_shanghai` int(11) NOT NULL,
  `dikang_shanghai` int(11) NOT NULL,
  `per_jingzhun` int(11) NOT NULL,
  `per_baoji` int(11) NOT NULL,
  `per_kangbao` int(11) NOT NULL,
  `per_pofang` int(11) NOT NULL,
  `per_mianshang` int(11) NOT NULL,
  `capability` int(11) NOT NULL DEFAULT '0',
  `max_capability` int(11) NOT NULL DEFAULT '0',
  `lover_uid` int(11) NOT NULL DEFAULT '0',
  `lover_name` varbinary(32) NOT NULL DEFAULT '',
  `authority_type` tinyint(4) NOT NULL DEFAULT '0',
  `forbid_talk_time` bigint(20) NOT NULL DEFAULT '0',
  `sublock_pw` varbinary(64) NOT NULL DEFAULT '',
  `rolechest_data_len` int(11) NOT NULL DEFAULT '0',
  `mentality_data` varbinary(512) NOT NULL DEFAULT '',
  `vip_data` varbinary(128) NOT NULL DEFAULT '',
  `active_degree_data` varbinary(512) NOT NULL DEFAULT '',
  `roleshop_data` varbinary(256) NOT NULL DEFAULT '',
  `welfare_data` varbinary(256) NOT NULL DEFAULT '',
  `rolehangup_data` varbinary(256) NOT NULL DEFAULT '',
  `rolecustom_data` varbinary(128) NOT NULL DEFAULT '',
  `itemcolddown_data` varbinary(256) NOT NULL DEFAULT '',
  `evaluate_data` varbinary(128) NOT NULL DEFAULT '',
  `monitor_data` varbinary(256) NOT NULL DEFAULT '',
  `title_data` varbinary(3500) NOT NULL DEFAULT '',
  `husongtask_data` varbinary(64) NOT NULL DEFAULT '',
  `roleactivity_data` varbinary(16384) NOT NULL DEFAULT '',
  `fbtowerdefend_data` varbinary(64) NOT NULL DEFAULT '',
  `last_single_chat_monitor_time` bigint(20) NOT NULL,
  `last_single_chat_monitor_msg` varbinary(512) NOT NULL DEFAULT '',
  `last_world_chat_monitor_time` bigint(20) NOT NULL,
  `last_world_chat_monitor_msg` varbinary(128) NOT NULL DEFAULT '',
  `last_mail_monitor_time` bigint(20) NOT NULL,
  `last_mail_monitor_subject` varbinary(128) NOT NULL DEFAULT '',
  `today_online_time` int(11) NOT NULL DEFAULT '0' COMMENT '当天在线时长',
  `lastday_online_time` int(11) NOT NULL DEFAULT '0' COMMENT '上一天在线时长',
  `common_data` varbinary(2048) NOT NULL DEFAULT '',
  `wing_data` varbinary(512) NOT NULL DEFAULT '',
  `role_cross_data` varbinary(1024) NOT NULL DEFAULT '',
  PRIMARY KEY (`role_attr_detail_id`),
  KEY `role_id_INX` (`role_id`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8;
/*!40101 SET character_set_client = @saved_cs_client */;
DROP TABLE IF EXISTS `role_attr_detail2`;
/*!40101 SET @saved_cs_client     = @@character_set_client */;
/*!40101 SET character_set_client = utf8 */;
CREATE TABLE `role_attr_detail2` (
  `role_attr_detail2_id` int(11) NOT NULL AUTO_INCREMENT,
  `role_id` int(11) NOT NULL DEFAULT '0',
  `rolechest_data` varbinary(25600) NOT NULL,
  `effect_data` varbinary(4096) NOT NULL DEFAULT '',
  `equipfb_data` varbinary(512) NOT NULL DEFAULT '',
  `guild_task_data` varbinary(128) NOT NULL DEFAULT '',
  `newequipfb_data` varbinary(1024) NOT NULL DEFAULT '',
  `mount_data` varbinary(512) NOT NULL DEFAULT '',
  `stone_data` varbinary(1024) NOT NULL DEFAULT '',
  `guild_xianshu_data` varbinary(16) NOT NULL DEFAULT '',
  `taskrecord_data` varbinary(4096) NOT NULL DEFAULT '',
  `taskinfo_data` varbinary(2048) NOT NULL DEFAULT '',
  `role_supply_data` varbinary(128) NOT NULL DEFAULT '',
  `maze_data` varbinary(128) NOT NULL DEFAULT '',
  `xiannv_data` varbinary(2048) NOT NULL DEFAULT '',
  `story_fb_data` varbinary(2048) NOT NULL DEFAULT '',
  `challenge_fb_data` varbinary(256) NOT NULL DEFAULT '',
  `convert_record_data` varbinary(4096) NOT NULL DEFAULT '',
  `fight_mount_data` varbinary(512) NOT NULL DEFAULT '',
  `mojiefb_data` varbinary(128) NOT NULL DEFAULT '',
  `equipsuit_data` varbinary(64) NOT NULL DEFAULT '',
  `shenzhuang` varbinary(256) NOT NULL DEFAULT '',
  `csa_equip_data` varbinary(128) NOT NULL DEFAULT '',
  PRIMARY KEY (`role_attr_detail2_id`),
  KEY `role_id_inx` (`role_id`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8;
/*!40101 SET character_set_client = @saved_cs_client */;
DROP TABLE IF EXISTS `role_attr_detail3`;
/*!40101 SET @saved_cs_client     = @@character_set_client */;
/*!40101 SET character_set_client = utf8 */;
CREATE TABLE `role_attr_detail3` (
  `role_attr_detail3_id` int(11) NOT NULL AUTO_INCREMENT,
  `role_id` int(11) NOT NULL DEFAULT '0',
  `discount_buy_data` varbinary(1700) NOT NULL DEFAULT '',
  `other_module_data` varbinary(1024) NOT NULL DEFAULT '',
  `qingyuan_data` varbinary(4096) NOT NULL DEFAULT '',
  `role_goal_data` varbinary(768) NOT NULL DEFAULT '',
  `shizhuang_data` varbinary(512) NOT NULL DEFAULT '',
  `history_cap_data` varbinary(256) NOT NULL DEFAULT '',
  `skill_other_data` varbinary(64) NOT NULL DEFAULT '',
  `role_guild_data` varbinary(2048) NOT NULL,
  `shengwang_data` varbinary(64) NOT NULL,
  `chengjiu_data` varbinary(8192) NOT NULL,
  `dailyfb_data` varbinary(512) NOT NULL,
  `lifeskill_data` varbinary(128) NOT NULL,
  `baby_data` varbinary(2048) NOT NULL,
  `shenge_system_data` varbinary(8192) NOT NULL,
  `zero_gift_data` varbinary(256) NOT NULL,
  `mysterious_shop_in_mall_data` varbinary(256) NOT NULL,
  `friend_exp_bottle_data` varbinary(64) NOT NULL,
  `shenshou` varbinary(25600) NOT NULL DEFAULT '',
  `img_fuling_data` varbinary(256) NOT NULL DEFAULT '',
  PRIMARY KEY (`role_attr_detail3_id`),
  KEY `role_id_inx` (`role_id`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8;
/*!40101 SET character_set_client = @saved_cs_client */;
DROP TABLE IF EXISTS `role_attr_detail4`;
/*!40101 SET @saved_cs_client     = @@character_set_client */;
/*!40101 SET character_set_client = utf8 */;
CREATE TABLE `role_attr_detail4` (
  `role_attr_detail4_id` int(11) NOT NULL AUTO_INCREMENT,
  `role_id` int(11) NOT NULL DEFAULT '0',
  `tuhaojin_data` varbinary(64) NOT NULL,
  `bigchatface_data` varbinary(64) NOT NULL,
  `pet_data` varbinary(4096) NOT NULL,
  `phase_fb_data` varbinary(2048) NOT NULL,
  `vip_fb_data` varbinary(64) NOT NULL,
  `huashen_data` varbinary(1024) NOT NULL,
  `magic_card_data` varbinary(512) NOT NULL,
  `mitama_data` varbinary(512) NOT NULL,
  `equipment_data` varbinary(512) NOT NULL,
  `chinese_zodiac_data` varbinary(9216) NOT NULL,
  `friend_gift` varbinary(2048) NOT NULL,
  `follow_boss` varbinary(2048) NOT NULL DEFAULT '',
  `gold_vip` varbinary(128) NOT NULL DEFAULT '',
  `rune_system` varbinary(9216) NOT NULL DEFAULT '',
  `magical_precious_data` varbinary(2048) NOT NULL DEFAULT '',
  PRIMARY KEY (`role_attr_detail4_id`),
  KEY `role_id_inx` (`role_id`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8;
/*!40101 SET character_set_client = @saved_cs_client */;
DROP TABLE IF EXISTS `role_attr_detail5`;
/*!40101 SET @saved_cs_client     = @@character_set_client */;
/*!40101 SET character_set_client = utf8 */;
CREATE TABLE `role_attr_detail5` (
  `role_attr_detail5_id` int(11) NOT NULL AUTO_INCREMENT,
  `role_id` int(11) NOT NULL DEFAULT '0',
  `multi_mount_data` varbinary(1024) NOT NULL,
  `personalize_window_data` varbinary(768) NOT NULL,
  `xunzhang` varbinary(128) NOT NULL,
  `zhibao` varbinary(256) NOT NULL,
  `halo` varbinary(512) NOT NULL,
  `shen_gong` varbinary(512) NOT NULL,
  `shen_yi` varbinary(512) NOT NULL,
  `jingling` varbinary(3072) NOT NULL,
  `xiannv_shouhu` varbinary(512) NOT NULL,
  `jingling_fazhen` varbinary(512) NOT NULL,
  `jingling_guanghuan` varbinary(512) NOT NULL,
  `shenzhou_weapon_data` varbinary(2500) NOT NULL,
  `lieming_bag` varbinary(1024) NOT NULL,
  `cardzu` varbinary(2048) NOT NULL,
  `zhuansheng_equip` varbinary(2048) NOT NULL,
  `mojie` varbinary(128) NOT NULL,
  `shenbing` varbinary(128) NOT NULL,
  `tuitufb_data` varbinary(20480) NOT NULL,
  `footprint` varbinary(512) NOT NULL,
  `cloak` varbinary(512) NOT NULL,
  `role_precious_boss` varbinary(64) NOT NULL DEFAULT '',
  PRIMARY KEY (`role_attr_detail5_id`),
  KEY `role_id_inx` (`role_id`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8 ROW_FORMAT=DYNAMIC;
/*!40101 SET character_set_client = @saved_cs_client */;
DROP TABLE IF EXISTS `role_attr_detail6`;
/*!40101 SET @saved_cs_client     = @@character_set_client */;
/*!40101 SET character_set_client = utf8 */;
CREATE TABLE `role_attr_detail6` (
  `role_attr_detail6_id` int(11) NOT NULL AUTO_INCREMENT,
  `role_id` int(11) NOT NULL DEFAULT '0',
  `couple_mount_data` varbinary(2048) NOT NULL DEFAULT '',
  `shengxingzhuli` varbinary(32) NOT NULL DEFAULT '',
  `card_data` varbinary(2048) NOT NULL,
  `huguozhili` varbinary(256) NOT NULL,
  `role_cross_rand_activity_data` varbinary(1024) NOT NULL DEFAULT '',
  `followboss_data` varbinary(2048) NOT NULL,
  `shenqi_data` varbinary(3264) NOT NULL,
  `shizhuang_extend_data` varbinary(1024) NOT NULL,
  `greate_soldier_data` varbinary(6144) NOT NULL,
  `talent` varbinary(4096) NOT NULL,
  `boss_handbook_data` varbinary(1024) NOT NULL,
  `suoyaota_fb_data` varbinary(20480) NOT NULL,
  `yaoshi_data` varbinary(512) NOT NULL,
  `toushi_data` varbinary(512) NOT NULL,
  `qilinbi_data` varbinary(512) NOT NULL,
  PRIMARY KEY (`role_attr_detail6_id`),
  KEY `role_id_idx` (`role_id`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8;
/*!40101 SET character_set_client = @saved_cs_client */;
DROP TABLE IF EXISTS `role_attr_detail7`;
/*!40101 SET @saved_cs_client     = @@character_set_client */;
/*!40101 SET character_set_client = utf8 */;
CREATE TABLE `role_attr_detail7` (
  `role_attr_detail7_id` int(11) NOT NULL AUTO_INCREMENT,
  `role_id` int(11) NOT NULL,
  `mask_data` varbinary(512) NOT NULL DEFAULT '',
  `xianbao_data` varbinary(512) NOT NULL DEFAULT '',
  `lingzhu_data` varbinary(512) NOT NULL DEFAULT '',
  `tianshenhuti_data` varbinary(512) NOT NULL DEFAULT '',
  `cross_global_data` varbinary(1024) NOT NULL,
  `lingchong_data` varbinary(512) NOT NULL,
  `linggong_data` varbinary(512) NOT NULL,
  `lingqi_data` varbinary(512) NOT NULL,
  `upgrade_card_buy_data` varbinary(256) NOT NULL,
  `dressing_room_data` varbinary(1024) NOT NULL,
  `add_attr_item_data` varbinary(1024) NOT NULL,
  `recent_single_chat_vip` varbinary(1024) NOT NULL,
  `xianzunka_data` varbinary(128) NOT NULL,
  PRIMARY KEY (`role_attr_detail7_id`) USING BTREE,
  KEY `role_id_idx` (`role_id`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8;
/*!40101 SET character_set_client = @saved_cs_client */;
DROP TABLE IF EXISTS `role_attr_detail8`;
/*!40101 SET @saved_cs_client     = @@character_set_client */;
/*!40101 SET character_set_client = utf8 */;
CREATE TABLE `role_attr_detail8` (
  `role_attr_detail8_id` int(11) NOT NULL AUTO_INCREMENT,
  `role_id` int(11) NOT NULL,
  `red_equip_collect_data` varbinary(51200) NOT NULL,
  `imp_guard_data` varbinary(64) NOT NULL,
  `new_lieming_data` varbinary(512) NOT NULL,
  `special_stone_data` varbinary(512) NOT NULL,
  PRIMARY KEY (`role_attr_detail8_id`),
  KEY `role_id_idx` (`role_id`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8;
/*!40101 SET character_set_client = @saved_cs_client */;
DROP TABLE IF EXISTS `role_attr_detail9`;
/*!40101 SET @saved_cs_client     = @@character_set_client */;
/*!40101 SET character_set_client = utf8 */;
CREATE TABLE `role_attr_detail9` (
  `role_attr_detail9_id` int(11) NOT NULL AUTO_INCREMENT,
  `role_id` int(11) NOT NULL,
  `orange_equip_collect_data` varbinary(51200) NOT NULL DEFAULT '',
  PRIMARY KEY (`role_attr_detail9_id`),
  KEY `role_id_idx` (`role_id`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8;
/*!40101 SET character_set_client = @saved_cs_client */;
DROP TABLE IF EXISTS `role_id_map`;
/*!40101 SET @saved_cs_client     = @@character_set_client */;
/*!40101 SET character_set_client = utf8 */;
CREATE TABLE `role_id_map` (
  `idrole_id_map` bigint(20) NOT NULL AUTO_INCREMENT,
  `is_use` int(11) NOT NULL DEFAULT '0',
  PRIMARY KEY (`idrole_id_map`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8;
/*!40101 SET character_set_client = @saved_cs_client */;
DROP TABLE IF EXISTS `role_name_map`;
/*!40101 SET @saved_cs_client     = @@character_set_client */;
/*!40101 SET character_set_client = utf8 */;
CREATE TABLE `role_name_map` (
  `idrole_name_map` bigint(20) NOT NULL AUTO_INCREMENT,
  `db_index` int(11) NOT NULL DEFAULT '0',
  `role_id` int(11) NOT NULL DEFAULT '0',
  `role_name` varbinary(32) NOT NULL DEFAULT '',
  `plat_user_name` varbinary(64) NOT NULL DEFAULT '',
  PRIMARY KEY (`idrole_name_map`),
  KEY `role_name_index` (`role_name`) USING BTREE,
  KEY `role_id_index` (`role_id`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8;
/*!40101 SET character_set_client = @saved_cs_client */;
DROP TABLE IF EXISTS `roleskill`;
/*!40101 SET @saved_cs_client     = @@character_set_client */;
/*!40101 SET character_set_client = utf8 */;
CREATE TABLE `roleskill` (
  `idroleskill` bigint(20) NOT NULL AUTO_INCREMENT,
  `role_id` int(11) NOT NULL DEFAULT '0',
  `skill_index` int(11) NOT NULL DEFAULT '0',
  `FOR_INDEX` bigint(20) NOT NULL DEFAULT '0',
  `skill_level` int(11) NOT NULL DEFAULT '0',
  `skill_id` int(11) NOT NULL DEFAULT '0',
  `last_perform_time` bigint(20) NOT NULL DEFAULT '0',
  `skill_exp` int(11) NOT NULL DEFAULT '0',
  PRIMARY KEY (`idroleskill`),
  KEY `ROLE_ID_INDEX` (`role_id`) USING BTREE,
  KEY `ROLE_SKILL_INDEX` (`FOR_INDEX`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8;
/*!40101 SET character_set_client = @saved_cs_client */;
DROP TABLE IF EXISTS `spacerecord`;
/*!40101 SET @saved_cs_client     = @@character_set_client */;
/*!40101 SET character_set_client = utf8 */;
CREATE TABLE `spacerecord` (
  `id_record` bigint(20) NOT NULL AUTO_INCREMENT,
  `record_unq_id` bigint(20) NOT NULL DEFAULT '0',
  `owner_id` int(11) NOT NULL DEFAULT '0',
  `from_role_id` int(11) NOT NULL DEFAULT '0',
  `to_role_id` int(11) NOT NULL DEFAULT '0',
  `happen_timestamp` bigint(20) NOT NULL DEFAULT '0',
  `happen_space_uid` int(11) NOT NULL,
  `type` int(11) NOT NULL DEFAULT '0',
  `is_huifu` int(11) NOT NULL DEFAULT '0',
  `msg` varbinary(64) NOT NULL DEFAULT '',
  PRIMARY KEY (`id_record`),
  KEY `record_unq_id` (`record_unq_id`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8;
/*!40101 SET character_set_client = @saved_cs_client */;
DROP TABLE IF EXISTS `systemmail`;
/*!40101 SET @saved_cs_client     = @@character_set_client */;
/*!40101 SET character_set_client = utf8 */;
CREATE TABLE `systemmail` (
  `systemmail_id` bigint(20) NOT NULL AUTO_INCREMENT,
  `uid` int(11) NOT NULL DEFAULT '0',
  `recv_time` bigint(20) NOT NULL DEFAULT '0' COMMENT '收到邮件时间',
  `kind` int(11) NOT NULL DEFAULT '0',
  `is_read` int(11) NOT NULL DEFAULT '0' COMMENT '是否已读',
  `is_lock` int(11) NOT NULL DEFAULT '0' COMMENT '是否加锁',
  `coin` int(11) NOT NULL DEFAULT '0',
  `coin_bind` int(11) NOT NULL DEFAULT '0',
  `gold` int(11) NOT NULL DEFAULT '0',
  `gold_bind` int(11) NOT NULL DEFAULT '0',
  `subject` varbinary(128) NOT NULL DEFAULT '' COMMENT '邮件主题',
  `content` varbinary(512) NOT NULL DEFAULT '' COMMENT '邮件内容',
  `item_id1` int(11) NOT NULL DEFAULT '0' COMMENT '物品ID1',
  `item_is_bind1` tinyint(4) NOT NULL DEFAULT '0',
  `item_num1` int(11) NOT NULL DEFAULT '0' COMMENT '物品数量',
  `item_invalid_time1` bigint(20) NOT NULL DEFAULT '0' COMMENT '物品失效时间',
  `item_param1` varbinary(1024) NOT NULL DEFAULT '' COMMENT '物品参数',
  `item_id2` int(11) NOT NULL DEFAULT '0',
  `item_is_bind2` tinyint(4) NOT NULL DEFAULT '0',
  `item_num2` int(11) NOT NULL DEFAULT '0',
  `item_invalid_time2` bigint(20) NOT NULL DEFAULT '0',
  `item_param2` varbinary(1024) NOT NULL DEFAULT '',
  `item_id3` int(11) NOT NULL DEFAULT '0',
  `item_is_bind3` tinyint(4) NOT NULL DEFAULT '0',
  `item_num3` int(11) NOT NULL DEFAULT '0',
  `item_invalid_time3` bigint(20) NOT NULL DEFAULT '0',
  `item_param3` varbinary(1024) NOT NULL DEFAULT '',
  `virtual_item_data` varbinary(256) NOT NULL DEFAULT '',
  PRIMARY KEY (`systemmail_id`),
  KEY `role_id_index` (`uid`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8;
/*!40101 SET character_set_client = @saved_cs_client */;
DROP TABLE IF EXISTS `teamrank`;
/*!40101 SET @saved_cs_client     = @@character_set_client */;
/*!40101 SET character_set_client = utf8 */;
CREATE TABLE `teamrank` (
  `idteamrank` bigint(20) NOT NULL AUTO_INCREMENT,
  `rank_index` int(11) NOT NULL DEFAULT '-1',
  `uid1` int(11) NOT NULL DEFAULT '0',
  `uid2` int(11) NOT NULL DEFAULT '0',
  `uid3` int(11) NOT NULL DEFAULT '0',
  `user_name1` varbinary(32) NOT NULL DEFAULT '',
  `user_name2` varbinary(32) NOT NULL DEFAULT '',
  `user_name3` varbinary(32) NOT NULL DEFAULT '',
  `camp1` tinyint(4) NOT NULL DEFAULT '0',
  `camp2` tinyint(4) NOT NULL DEFAULT '0',
  `camp3` tinyint(4) NOT NULL DEFAULT '0',
  `rank_type` int(11) NOT NULL DEFAULT '0',
  `rank_value` bigint(20) NOT NULL DEFAULT '0',
  `flexible_int` int(11) NOT NULL DEFAULT '0',
  `flexible_ll` bigint(20) NOT NULL DEFAULT '0',
  PRIMARY KEY (`idteamrank`),
  KEY `TEAM_RANK_INDEX` (`rank_index`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8;
/*!40101 SET character_set_client = @saved_cs_client */;
DROP TABLE IF EXISTS `tuodan`;
/*!40101 SET @saved_cs_client     = @@character_set_client */;
/*!40101 SET character_set_client = utf8 */;
CREATE TABLE `tuodan` (
  `tuodan_id` bigint(20) NOT NULL AUTO_INCREMENT,
  `role_id` int(11) NOT NULL DEFAULT '0',
  `create_time` bigint(20) NOT NULL DEFAULT '0',
  `notice` varbinary(256) NOT NULL,
  PRIMARY KEY (`tuodan_id`),
  KEY `role_id` (`role_id`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8;
/*!40101 SET character_set_client = @saved_cs_client */;
DROP TABLE IF EXISTS `worldstatus`;
/*!40101 SET @saved_cs_client     = @@character_set_client */;
/*!40101 SET character_set_client = utf8 */;
CREATE TABLE `worldstatus` (
  `idworldstatus` bigint(20) NOT NULL AUTO_INCREMENT,
  `FOR_INDEX` bigint(20) NOT NULL DEFAULT '0',
  `start_time` bigint(20) NOT NULL DEFAULT '0',
  `world_time` int(11) NOT NULL DEFAULT '0',
  `last_update_dayid` bigint(20) NOT NULL DEFAULT '0',
  `activity_open_records` varbinary(96) NOT NULL DEFAULT '0',
  `toprank_data` varbinary(3072) NOT NULL DEFAULT '',
  `xianmengzhan_mengzhu_id` int(11) NOT NULL DEFAULT '0',
  `common_data` varbinary(5120) NOT NULL DEFAULT '',
  `challenge_field_data` varbinary(1024) NOT NULL DEFAULT '',
  `rand_activity_data` varbinary(51200) NOT NULL DEFAULT '',
  `world_event_data` varbinary(512) NOT NULL DEFAULT '',
  `csa_rank_data` varbinary(512) NOT NULL DEFAULT '',
  `csa_other_data` varbinary(256) NOT NULL DEFAULT '',
  `register_limit` int(11) NOT NULL DEFAULT '0',
  `boss_refresh_data` varbinary(1024) NOT NULL DEFAULT '',
  `cross_guildbattle_data` varbinary(1024) NOT NULL DEFAULT '',
  `csa_boss_rank_data` varbinary(512) NOT NULL DEFAULT '',
  PRIMARY KEY (`idworldstatus`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8;
/*!40101 SET character_set_client = @saved_cs_client */;
DROP TABLE IF EXISTS `worldstatus2`;
/*!40101 SET @saved_cs_client     = @@character_set_client */;
/*!40101 SET character_set_client = utf8 */;
CREATE TABLE `worldstatus2` (
  `idworldstatus2` bigint(20) NOT NULL AUTO_INCREMENT,
  `FOR_INDEX` bigint(20) NOT NULL DEFAULT '0',
  `cross_rand_activity_data` varbinary(1024) NOT NULL DEFAULT '',
  `cross_rand_activity_big_data` varbinary(1024) NOT NULL DEFAULT '',
  `wedding_data` varbinary(1024) NOT NULL,
  `cross_rand_activity_cloud_purchase_data` varbinary(30720) NOT NULL DEFAULT '',
  `drop_log_list_data` varbinary(8192) NOT NULL,
  `rand_activity_data2` varbinary(12800) NOT NULL,
  PRIMARY KEY (`idworldstatus2`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8;
/*!40101 SET character_set_client = @saved_cs_client */;
/*!40103 SET TIME_ZONE=@OLD_TIME_ZONE */;

/*!40101 SET SQL_MODE=@OLD_SQL_MODE */;
/*!40014 SET FOREIGN_KEY_CHECKS=@OLD_FOREIGN_KEY_CHECKS */;
/*!40014 SET UNIQUE_CHECKS=@OLD_UNIQUE_CHECKS */;
/*!40101 SET CHARACTER_SET_CLIENT=@OLD_CHARACTER_SET_CLIENT */;
/*!40101 SET CHARACTER_SET_RESULTS=@OLD_CHARACTER_SET_RESULTS */;
/*!40101 SET COLLATION_CONNECTION=@OLD_COLLATION_CONNECTION */;
/*!40111 SET SQL_NOTES=@OLD_SQL_NOTES */;

