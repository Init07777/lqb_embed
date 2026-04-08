import matplotlib.pyplot as plt
import numpy as np

# 1. 导入弹簧振子简谐运动的测量数据
# 时间（单位：ms）、位移（单位：cm）、速度（单位：cm/s）
时间 = [100, 200, 300, 400, 500, 600, 700, 800, 900, 1000, 1100, 1200, 1300, 1400, 1500, 1600, 1700, 1800]
位移 = [2.34, 8.90, 15.67, 22.34, 25.00, 22.15, 15.32, 8.15, 1.90, 2.12, 9.01, 16.02, 22.03, 24.98, 22.01, 15.03, 8.02, 1.89]
速度 = [15.67, 22.15, 18.90, 8.90, 0.12, -10.23, -20.12, -22.34, -15.67, 10.34, 20.45, 19.01, 9.01, 0.23, -10.45, -20.01, -22.03, -15.03]

# 2. 设置中文字体（避免中文乱码）
plt.rcParams['font.sans-serif'] = ['WenQuanYi Zen Hei', 'SimHei', 'Arial Unicode MS']
plt.rcParams['axes.unicode_minus'] = False  # 解决负号显示异常问题

# 3. 创建画布（设置合适的尺寸，便于观察）
plt.figure(figsize=(12, 6))

# 4. 绘制位移-时间曲线（蓝色实线+圆点标记，区分数据点）
plt.plot(时间, 位移, 'o-', color='#1f77b4', linewidth=2.5, markersize=6, label='位移 (cm)')

# 5. 绘制速度-时间曲线（红色实线+方形标记，与位移曲线区分）
plt.plot(时间, 速度, 's-', color='#ff7f0e', linewidth=2.5, markersize=6, label='速度 (cm/s)')

# 6. 添加图表细节（标题、坐标轴标签、网格、图例等）
plt.title('弹簧振子简谐运动位移-时间与速度-时间关系图', fontsize=16, fontweight='bold', pad=20)
plt.xlabel('时间 (ms)', fontsize=12, fontweight='bold')  # x轴：时间，单位毫秒
plt.ylabel('数值', fontsize=12, fontweight='bold')        # y轴：位移（cm）和速度（cm/s）的统一数值轴

# 添加网格（虚线网格，便于读取数据）
plt.grid(True, linestyle='--', alpha=0.7, linewidth=0.8)

# 添加图例（位于图表右上角，避免遮挡曲线）
plt.legend(loc='upper right', fontsize=11, frameon=True, fancybox=True, shadow=True)

# 调整坐标轴范围（让曲线居中显示，避免边缘挤压）
plt.xlim(50, 1850)  # 时间轴：略小于最小时间，略大于最大时间
plt.ylim(-30, 30)   # 数值轴：覆盖速度最小值（-22+余量）和位移最大值（25+余量）

# 7. 保存图表（高分辨率保存，可插入PPT）
plt.tight_layout()  # 自动调整布局，避免文字被截断

plt.show()

