<template>
  <div class="min-h-screen bg-gradient-to-br from-slate-900 via-slate-800 to-black text-white p-6 font-sans">
    <div class="max-w-7xl mx-auto">
      <header class="mb-8 border-b border-slate-700 pb-4 flex items-center justify-between">
        <div>
          <h1 class="text-4xl font-extrabold text-transparent bg-clip-text bg-gradient-to-r from-blue-400 to-emerald-400">
            星辰校园智航系统
          </h1>
          <p class="text-slate-400 mt-2">基于 C 核心引擎的拓扑导航地图</p>
        </div>
        <div class="space-x-4">
          <el-button type="primary" plain @click="fetchData" :loading="loading">
            <el-icon class="mr-1"><RefreshRight /></el-icon> 刷新地图
          </el-button>
        </div>
      </header>

      <div class="grid grid-cols-1 lg:grid-cols-3 gap-8">
        <!-- 左侧：控制面板 -->
        <div class="lg:col-span-1 space-y-6">
          <el-card class="box-card !bg-slate-800/50 !border-slate-700 !text-white backdrop-blur-md">
            <template #header>
              <div class="card-header font-bold text-lg text-blue-300">
                <el-icon><Location /></el-icon> 路径规划
              </div>
            </template>
            <el-form :model="form" ref="formRef" :rules="rules" label-position="top">
              <el-form-item label="起点建筑" prop="source">
                <el-select v-model="form.source" placeholder="请选择起点" class="w-full">
                  <el-option v-for="b in buildings" :key="b.id" :label="b.name" :value="b.id" />
                </el-select>
              </el-form-item>
              <el-form-item label="终点建筑" prop="target">
                <el-select v-model="form.target" placeholder="请选择终点" class="w-full">
                  <el-option v-for="b in buildings" :key="b.id" :label="b.name" :value="b.id" />
                </el-select>
              </el-form-item>
              
              <div class="flex flex-col space-y-3 mt-4">
                <el-button type="primary" @click="handleShortestPath" :loading="calculating" class="w-full !rounded-md !ml-0">
                  计算最短路径 (Dijkstra)
                </el-button>
                <el-button type="success" plain @click="handleAllPaths" :loading="calculating" class="w-full !rounded-md !ml-0">
                  探索所有可行路径 (DFS)
                </el-button>
              </div>
            </el-form>
          </el-card>

          <el-card class="box-card !bg-slate-800/50 !border-slate-700 !text-white backdrop-blur-md">
            <template #header>
              <div class="card-header font-bold text-lg text-emerald-300">
                <el-icon><Connection /></el-icon> 校园基建规划
              </div>
            </template>
            <p class="text-sm text-slate-400 mb-4">生成连通所有建筑的最小代价路径网。</p>
            <el-button type="warning" @click="handleMST" :loading="calculating" class="w-full !rounded-md">
              生成最小生成树 (Kruskal)
            </el-button>
          </el-card>

          <transition name="el-fade-in">
            <div v-if="resultText" class="p-4 bg-slate-900 rounded-lg border border-slate-700">
              <h3 class="text-blue-400 font-bold mb-2">计算结果：</h3>
              <p class="text-sm text-slate-300 leading-relaxed whitespace-pre-wrap">{{ resultText }}</p>
            </div>
          </transition>
        </div>

        <!-- 右侧：地图可视化 -->
        <div class="lg:col-span-2">
          <div class="relative w-full h-[600px] bg-slate-900 rounded-2xl border-2 border-slate-700 overflow-hidden shadow-2xl">
            <!-- 网格背景 -->
            <div class="absolute inset-0 opacity-20" style="background-image: linear-gradient(#4b5563 1px, transparent 1px), linear-gradient(90deg, #4b5563 1px, transparent 1px); background-size: 20px 20px;"></div>
            
            <!-- SVG 绘制连线 -->
            <svg class="absolute inset-0 w-full h-full pointer-events-none">
              <!-- 所有基础路径 -->
              <line 
                v-for="p in paths" 
                :key="'base-'+p.id"
                :x1="getPos(p.sourceId).x + '%'" 
                :y1="getPos(p.sourceId).y + '%'" 
                :x2="getPos(p.targetId).x + '%'" 
                :y2="getPos(p.targetId).y + '%'" 
                stroke="#334155" 
                stroke-width="2"
                stroke-dasharray="4 4"
              />
              
              <!-- 高亮路径 -->
              <line 
                v-for="p in highlightedPaths" 
                :key="'high-'+p.id"
                :x1="getPos(p.sourceId).x + '%'" 
                :y1="getPos(p.sourceId).y + '%'" 
                :x2="getPos(p.targetId).x + '%'" 
                :y2="getPos(p.targetId).y + '%'" 
                stroke="#3b82f6" 
                stroke-width="4"
                stroke-linecap="round"
                class="animate-pulse"
              />
            </svg>

            <!-- 绘制建筑节点 -->
            <el-tooltip
              v-for="b in buildings" 
              :key="b.id"
              :content="b.name + ' - ' + b.description"
              placement="top"
              effect="light"
            >
              <div 
                class="absolute w-8 h-8 -ml-4 -mt-4 rounded-full flex items-center justify-center cursor-pointer transition-transform hover:scale-125 z-10"
                :class="isNodeHighlighted(b.id) ? 'bg-blue-500 shadow-[0_0_15px_rgba(59,130,246,0.8)]' : 'bg-slate-600 border-2 border-slate-400'"
                :style="{ left: b.x + '%', top: b.y + '%' }"
                @click="selectNode(b.id)"
              >
                <el-icon :class="isNodeHighlighted(b.id) ? 'text-white' : 'text-slate-300'"><OfficeBuilding /></el-icon>
                <div class="absolute top-9 whitespace-nowrap text-xs font-bold" :class="isNodeHighlighted(b.id) ? 'text-blue-400' : 'text-slate-400'">
                  {{ b.name }}
                </div>
              </div>
            </el-tooltip>
          </div>
        </div>
      </div>
    </div>
  </div>
</template>

<script setup>
import { ref, onMounted, computed } from 'vue'
import { ElMessage } from 'element-plus'
import { getBuildings, getPaths, calculateShortestPath, calculateAllPaths, calculateMST } from './api/index'
import { RefreshRight, Location, Connection, OfficeBuilding } from '@element-plus/icons-vue'

const buildings = ref([])
const paths = ref([])
const loading = ref(false)
const calculating = ref(false)

const formRef = ref(null)
const form = ref({
  source: '',
  target: ''
})

const rules = {
  source: [{ required: true, message: '请选择起点建筑', trigger: 'change' }],
  target: [{ required: true, message: '请选择终点建筑', trigger: 'change' }]
}

const highlightedPathIds = ref([])
const highlightedNodeIds = ref([])
const resultText = ref('')

const highlightedPaths = computed(() => {
  return paths.value.filter(p => highlightedPathIds.value.includes(p.id))
})

const isNodeHighlighted = (id) => {
  return highlightedNodeIds.value.includes(id)
}

const getPos = (id) => {
  const b = buildings.value.find(x => x.id === id)
  return b ? { x: b.x, y: b.y } : { x: 0, y: 0 }
}

const selectNode = (id) => {
  if (!form.value.source) form.value.source = id;
  else if (!form.value.target && form.value.source !== id) form.value.target = id;
  else {
    form.value.source = id;
    form.value.target = '';
  }
}

const fetchData = async () => {
  loading.value = true
  try {
    const [bRes, pRes] = await Promise.all([getBuildings(), getPaths()])
    buildings.value = bRes.data
    paths.value = pRes.data
    ElMessage.success('地图数据加载成功')
  } catch (error) {
    ElMessage.error('获取地图数据失败，请检查后端连接')
  } finally {
    loading.value = false
  }
}

const parseNodesFromPathEdges = (edgeIds) => {
  const nodes = new Set()
  edgeIds.forEach(eid => {
    const p = paths.value.find(x => x.id === eid)
    if (p) {
      nodes.add(p.sourceId)
      nodes.add(p.targetId)
    }
  })
  return Array.from(nodes)
}

const handleShortestPath = async () => {
  if (!formRef.value) return
  await formRef.value.validate(async (valid) => {
    if (valid) {
      if (form.value.source === form.value.target) {
        ElMessage.warning('起点和终点不能相同！')
        return
      }
      calculating.value = true
      try {
        const res = await calculateShortestPath(form.value.source, form.value.target)
        if (res.data.distance === -1 || !res.data.path_edges) {
          resultText.value = '两点之间不可达！'
          highlightedPathIds.value = []
          highlightedNodeIds.value = [form.value.source, form.value.target]
          ElMessage.warning('未能找到连通路径')
        } else {
          highlightedPathIds.value = res.data.path_edges
          highlightedNodeIds.value = parseNodesFromPathEdges(res.data.path_edges)
          resultText.value = `最短路径距离: ${res.data.distance}\n经过路径段数: ${res.data.path_edges.length}`
          ElMessage.success('计算完成')
        }
      } catch (e) {
        ElMessage.error('计算失败')
      } finally {
        calculating.value = false
      }
    } else {
      ElMessage.error('请填写完整表单信息')
    }
  })
}

const handleAllPaths = async () => {
  if (!formRef.value) return
  await formRef.value.validate(async (valid) => {
    if (valid) {
      if (form.value.source === form.value.target) {
        ElMessage.warning('起点和终点不能相同！')
        return
      }
      calculating.value = true
      try {
        const res = await calculateAllPaths(form.value.source, form.value.target)
        if (res.data.paths && res.data.paths.length > 0) {
          resultText.value = `共找到 ${res.data.paths.length} 条不同路径。已在图上高亮所有涉及的路段。`
          const allEdges = new Set()
          res.data.paths.forEach(path => path.forEach(p => allEdges.add(p)))
          highlightedPathIds.value = Array.from(allEdges)
          highlightedNodeIds.value = parseNodesFromPathEdges(Array.from(allEdges))
          ElMessage.success('成功遍历所有路径')
        } else {
          resultText.value = '两点之间没有任何路径。'
          highlightedPathIds.value = []
          highlightedNodeIds.value = [form.value.source, form.value.target]
          ElMessage.warning('未能找到连通路径')
        }
      } catch (e) {
        ElMessage.error('计算失败')
      } finally {
        calculating.value = false
      }
    } else {
      ElMessage.error('请选择起点和终点')
    }
  })
}

const handleMST = async () => {
  calculating.value = true
  form.value.source = ''
  form.value.target = ''
  try {
    const res = await calculateMST()
    if (res.data.edges) {
      highlightedPathIds.value = res.data.edges
      highlightedNodeIds.value = parseNodesFromPathEdges(res.data.edges)
      resultText.value = `最小生成树构建完毕！\n最小连通总代价 (距离): ${res.data.total_weight}`
      ElMessage.success('最小生成树生成完毕')
    }
  } catch (e) {
    ElMessage.error('计算生成树失败')
  } finally {
    calculating.value = false
  }
}

onMounted(() => {
  fetchData()
})
</script>

<style>
/* 覆盖 Element Plus 的一些默认样式以更符合暗黑主题 */
.el-card.is-always-shadow {
  box-shadow: 0 4px 6px -1px rgba(0, 0, 0, 0.5), 0 2px 4px -1px rgba(0, 0, 0, 0.3);
}
.el-form-item__label {
  color: #94a3b8 !important;
}
.el-input__wrapper {
  background-color: #1e293b !important;
  box-shadow: 0 0 0 1px #475569 inset !important;
}
.el-input__inner {
  color: #f8fafc !important;
}
</style>
