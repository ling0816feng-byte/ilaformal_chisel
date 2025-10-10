#!/usr/bin/env python3
"""
XiangShan IBuffer ILA 验证框架 - 项目概览生成器

本脚本生成项目的完整概览信息，包括：
- 项目结构统计
- 代码行数统计  
- 功能模块说明
- 验证覆盖率信息
- 构建状态检查
"""

import os
import sys
from pathlib import Path
from typing import Dict, List, Tuple
import json
from datetime import datetime

class ProjectOverview:
    """项目概览生成器"""
    
    def __init__(self, project_root: Path):
        self.project_root = project_root
        self.stats = {}
        
    def analyze_code_structure(self) -> Dict:
        """分析代码结构"""
        structure = {
            'source_files': [],
            'header_files': [],
            'cmake_files': [],
            'doc_files': [],
            'script_files': [],
            'total_lines': 0,
            'code_lines': 0,
            'comment_lines': 0,
            'blank_lines': 0
        }
        
        # 扫描所有文件
        for root, dirs, files in os.walk(self.project_root):
            # 跳过 build 目录
            if 'build' in dirs:
                dirs.remove('build')
                
            for file in files:
                file_path = Path(root) / file
                rel_path = file_path.relative_to(self.project_root)
                
                # 分类文件
                if file.endswith(('.cpp', '.cc', '.c')):
                    structure['source_files'].append(str(rel_path))
                elif file.endswith(('.h', '.hpp', '.hh')):
                    structure['header_files'].append(str(rel_path))
                elif file.endswith(('.cmake', 'CMakeLists.txt')):
                    structure['cmake_files'].append(str(rel_path))
                elif file.endswith(('.md', '.rst', '.txt')):
                    structure['doc_files'].append(str(rel_path))
                elif file.endswith(('.sh', '.py')):
                    structure['script_files'].append(str(rel_path))
                
                # 统计行数
                try:
                    lines = self.count_lines(file_path)
                    structure['total_lines'] += lines['total']
                    structure['code_lines'] += lines['code']
                    structure['comment_lines'] += lines['comments']
                    structure['blank_lines'] += lines['blank']
                except:
                    pass
                    
        return structure
    
    def count_lines(self, file_path: Path) -> Dict[str, int]:
        """统计文件行数"""
        stats = {'total': 0, 'code': 0, 'comments': 0, 'blank': 0}
        
        try:
            with open(file_path, 'r', encoding='utf-8', errors='ignore') as f:
                for line in f:
                    stats['total'] += 1
                    line = line.strip()
                    
                    if not line:
                        stats['blank'] += 1
                    elif line.startswith(('//')) or line.startswith('/*') or line.startswith('*') or line.startswith('#'):
                        stats['comments'] += 1
                    else:
                        stats['code'] += 1
        except:
            pass
            
        return stats
    
    def analyze_verification_properties(self) -> Dict:
        """分析验证性质"""
        properties = {
            'safety_properties': [
                'Buffer Overflow Protection',
                'Buffer Underflow Prevention', 
                'Pointer Bounds Checking',
                'Queue Consistency',
                'Output Validity',
                'State Consistency',
                'Buffer Integrity'
            ],
            'functional_properties': [
                'FIFO Ordering',
                'Bypass Correctness',
                'Flush Completeness',
                'Enqueue Correctness',
                'Dequeue Correctness'
            ],
            'advanced_properties': [
                'No Data Loss',
                'No Data Corruption',
                'Flow Control'
            ]
        }
        
        properties['total_count'] = (
            len(properties['safety_properties']) +
            len(properties['functional_properties']) + 
            len(properties['advanced_properties'])
        )
        
        return properties
    
    def check_build_status(self) -> Dict:
        """检查构建状态"""
        build_dir = self.project_root / 'build'
        bin_dir = build_dir / 'bin'
        
        status = {
            'build_dir_exists': build_dir.exists(),
            'bin_dir_exists': bin_dir.exists(),
            'executables': []
        }
        
        if bin_dir.exists():
            executables = ['ibuffer_verifier', 'ibuffer_ila_gen', 'ibuffer_test_suite']
            for exe in executables:
                exe_path = bin_dir / exe
                status['executables'].append({
                    'name': exe,
                    'exists': exe_path.exists(),
                    'size': exe_path.stat().st_size if exe_path.exists() else 0
                })
        
        return status
    
    def generate_overview(self) -> str:
        """生成完整项目概览"""
        
        # 分析各个方面
        structure = self.analyze_code_structure()
        properties = self.analyze_verification_properties()
        build_status = self.check_build_status()
        
        # 生成报告
        report = []
        
        # 标题
        report.append("🎯 XiangShan IBuffer ILA 验证框架 - 项目概览")
        report.append("=" * 60)
        report.append(f"生成时间: {datetime.now().strftime('%Y-%m-%d %H:%M:%S')}")
        report.append("")
        
        # 项目统计
        report.append("📊 项目统计")
        report.append("-" * 30)
        report.append(f"📁 源文件数量: {len(structure['source_files'])}")
        report.append(f"📄 头文件数量: {len(structure['header_files'])}")
        report.append(f"⚙️  CMake 文件: {len(structure['cmake_files'])}")
        report.append(f"📚 文档文件: {len(structure['doc_files'])}")
        report.append(f"🔧 脚本文件: {len(structure['script_files'])}")
        report.append("")
        
        # 代码统计
        report.append("📈 代码统计")
        report.append("-" * 30)
        report.append(f"总行数: {structure['total_lines']:,}")
        report.append(f"代码行数: {structure['code_lines']:,}")
        report.append(f"注释行数: {structure['comment_lines']:,}")
        report.append(f"空白行数: {structure['blank_lines']:,}")
        
        if structure['total_lines'] > 0:
            code_ratio = structure['code_lines'] / structure['total_lines'] * 100
            comment_ratio = structure['comment_lines'] / structure['total_lines'] * 100
            report.append(f"代码占比: {code_ratio:.1f}%")
            report.append(f"注释占比: {comment_ratio:.1f}%")
        report.append("")
        
        # 验证性质
        report.append("🛡️  验证性质覆盖")
        report.append("-" * 30)
        report.append(f"🔒 安全性质: {len(properties['safety_properties'])}")
        for prop in properties['safety_properties']:
            report.append(f"   • {prop}")
        
        report.append(f"⚙️  功能性质: {len(properties['functional_properties'])}")
        for prop in properties['functional_properties']:
            report.append(f"   • {prop}")
            
        report.append(f"🔬 高级性质: {len(properties['advanced_properties'])}")
        for prop in properties['advanced_properties']:
            report.append(f"   • {prop}")
        
        report.append(f"📊 性质总数: {properties['total_count']}")
        report.append("")
        
        # 构建状态
        report.append("🔧 构建状态")
        report.append("-" * 30)
        
        if build_status['build_dir_exists']:
            report.append("✅ Build 目录已创建")
            
            if build_status['bin_dir_exists']:
                report.append("✅ Bin 目录已创建")
                
                for exe_info in build_status['executables']:
                    if exe_info['exists']:
                        size_mb = exe_info['size'] / 1024 / 1024
                        report.append(f"✅ {exe_info['name']} ({size_mb:.1f} MB)")
                    else:
                        report.append(f"❌ {exe_info['name']} (未构建)")
            else:
                report.append("❌ Bin 目录不存在")
        else:
            report.append("❌ Build 目录不存在")
            report.append("💡 运行 './quick_start.sh' 开始构建")
        
        report.append("")
        
        # 关键文件列表
        report.append("📋 关键文件")
        report.append("-" * 30)
        
        key_files = [
            ('核心模型', 'src/ibuffer_ila_model.h'),
            ('验证框架', 'src/ibuffer_verification.h'), 
            ('工具函数', 'src/ibuffer_utils.h'),
            ('通用定义', 'src/xiangshan_common.h'),
            ('主程序', 'src/main_ibuffer.cpp'),
            ('构建配置', 'CMakeLists.txt'),
            ('使用说明', 'README.md'),
            ('快速开始', 'quick_start.sh')
        ]
        
        for desc, file_path in key_files:
            full_path = self.project_root / file_path
            if full_path.exists():
                lines = self.count_lines(full_path)['total']
                report.append(f"✅ {desc}: {file_path} ({lines} 行)")
            else:
                report.append(f"❌ {desc}: {file_path} (缺失)")
        
        report.append("")
        
        # 下一步建议
        report.append("🚀 下一步建议")
        report.append("-" * 30)
        
        if not build_status['build_dir_exists']:
            report.append("1. 运行 './quick_start.sh' 进行自动化构建")
            report.append("2. 或手动执行: mkdir build && cd build && cmake .. && make")
        elif not build_status['bin_dir_exists']:
            report.append("1. cd build && make -j$(nproc)")
        else:
            # 检查是否所有可执行文件都存在
            missing_exes = [exe['name'] for exe in build_status['executables'] if not exe['exists']]
            if missing_exes:
                report.append(f"1. 完成缺失的可执行文件构建: {', '.join(missing_exes)}")
            else:
                report.append("1. ./build/bin/ibuffer_verifier info  # 查看模型信息")
                report.append("2. ./build/bin/ibuffer_verifier safety 10  # 快速安全验证")
                report.append("3. ./build/bin/ibuffer_verifier all 20  # 完整验证")
        
        report.append("4. 阅读 README.md 了解详细使用方法")
        report.append("5. 查看 docs/ 目录获取更多文档")
        
        return "\n".join(report)

def main():
    """主函数"""
    
    # 获取项目根目录
    script_dir = Path(__file__).parent
    project_root = script_dir
    
    # 检查是否在正确的目录
    if not (project_root / 'CMakeLists.txt').exists():
        print("❌ 错误: 请在 IBUFFER_ILA 项目根目录运行此脚本")
        sys.exit(1)
    
    # 生成概览
    overview = ProjectOverview(project_root)
    report = overview.generate_overview()
    
    # 输出到控制台
    print(report)
    
    # 保存到文件
    output_file = project_root / 'PROJECT_OVERVIEW.txt'
    try:
        with open(output_file, 'w', encoding='utf-8') as f:
            f.write(report)
        print(f"\n💾 项目概览已保存到: {output_file}")
    except Exception as e:
        print(f"\n⚠️  无法保存概览文件: {e}")

if __name__ == '__main__':
    main()