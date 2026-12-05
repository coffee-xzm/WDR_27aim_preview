# WDR27自瞄预研
## 前言
赶在拆老车前一天调的
迭代过程中代码攒了太多答辩了，如果有时间的话（但愿）会慢慢把代码放出来
## 方案
### 自瞄
- 识别：传统视觉
- 量测模型：uv 装甲板4角点+2灯条各2角点直接输入
- 估计：在lio的odom系下进行观测，使用SKF融合lio的噪声。后端使用6dof esiekf，后验做卡方检验
- lio：对北理工导航开源进行改进，融入轮速观测
- 规划：显式计算跳变点，使用ruckig进行实时jerk约束规划，给出位置、速度、加速度前馈，1khz下发
- 跟随：双环pid+速度加速度前馈

### 指标
使用串行程序，未对性能和吞吐量做优化。
- 帧率：50~100fps
- cpu：约200%
- 重投影角点 平均欧式距离误差：18rad/s下 极差10,均值3（找不到截图了，记忆中是这样）
- 平台：神州 战神I7

### 效果演示
移动旋转

https://github.com/user-attachments/assets/30ad19ee-0708-47cf-9cfd-69e9cc0f0f49

移动旋转平移

https://github.com/user-attachments/assets/31c8ac08-d6d5-4d56-94fc-140c8157e7cf

倾斜旋转

https://github.com/user-attachments/assets/85a406a7-2c3c-4f23-b95c-efe1662c6330

18rad/s平移旋转

https://github.com/user-attachments/assets/36fd1431-8527-4517-9eeb-1366983d2595

6dof

https://github.com/user-attachments/assets/ab206b40-cb9e-41df-80e4-6c22997d6d60

## 参考
- 同济大学superpower战队  
  [sp_vision_25](https://github.com/TongjiSuperPower/sp_vision_25)
- 北京理工大学 追梦战队
  [navi_minco_bit](https://github.com/Walker152/navi_minco_bit)
- 中国科学技术大学 RoboWalker战队
  [RM2025-哨兵机器人算法及技术报告开源](https://bbs.robomaster.com/article/803727)
- 武汉科技大学 崇实战队
  [awakening](https://github.com/WUST-RM/awakening)