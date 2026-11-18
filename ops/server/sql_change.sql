CREATE INDEX `role_id_idx` ON `role_attr_detail8`(`role_id`) USING BTREE ;

CREATE TABLE `role_attr_detail9` (
  `role_attr_detail9_id` int(11) NOT NULL AUTO_INCREMENT,
  `role_id` int(11) NOT NULL,
  `orange_equip_collect_data` varbinary(51200) NOT NULL DEFAULT '',
  PRIMARY KEY (`role_attr_detail9_id`),
  KEY `role_id_idx` (`role_id`) USING BTREE
) ENGINE=InnoDB DEFAULT CHARSET=utf8 ROW_FORMAT=COMPACT;

INSERT INTO role_attr_detail9(role_id) SELECT role_id FROM role WHERE role_id > 0;