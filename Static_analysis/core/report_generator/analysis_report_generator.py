"""分析报告生成器"""

from typing import Dict, Any


class AnalysisReportGenerator:
    """分析报告生成器"""
    
    @staticmethod
    def print_analysis_report(result: Dict[str, Any]):
        """打印分析报告"""
        print("\n" + "=" * 60)
        print("安全分析报告")
        print("=" * 60)
        
        if "error" in result:
            print(f"错误: {result['error']}")
            return
        
        print(f"\n【基本信息】")
        print(f"  文件: {result.get('filename', 'N/A')}")
        print(f"  函数: {result.get('function_name', 'N/A')}")
        print(f"  危险调用数: {result.get('dangerous_calls_count', 0)}")
        print(f"  分析迭代: {result.get('iterations', 0)}")
        
        verdict = result.get('verdict', 'UNKNOWN')
        confidence = result.get('confidence', 0.0)
        
        verdict_tag = {
            'TRUE_POSITIVE': '[TP]',
            'FALSE_POSITIVE': '[FP]',
            'NEED_MORE_CONTEXT': '[NMC]',
            'ERROR': '[ERR]'
        }.get(verdict, '[UNK]')
        
        print(f"\n【判定结果】")
        print(f"  {verdict_tag} 结论: {verdict}")
        print(f"  置信度: {confidence:.1%}")
        print(f"  原因: {result.get('why', 'N/A')}")
        
        # 显示可达性/输入路径状态（用于辅助阅读，不作为硬性门槛）
        reachability = result.get('guided_analysis', {}).get('reachability', '')
        if reachability:
            text = str(reachability).lower()
            unverified = any(kw in text for kw in [
                '无法确定', '不能确定', '无法确认', '未确认',
                '假设', '推测', '可能', '大概', '似乎', '猜测',
                'cannot determine', 'unable to confirm', 'unclear', 'assume', 'assumption', 'likely'
            ])

            input_path_verified = any(kw in text for kw in [
                '可控输入', '不受信任', '外部输入', '用户输入', 'http', 'cgi', 'handler', 'request'
            ])

            if input_path_verified:
                status = "[OK] 输入路径可达"
            else:
                status = "[WARN] 未完全验证" if unverified else "[OK] 已验证"

            print(f"  可达性: {status}")
        
        if result.get('vulnerability_type'):
            print(f"  漏洞类型: {result['vulnerability_type']}")
        
        # 漏洞传播路径可视化
        path = result.get('vulnerability_path', [])
        if path:
            print(f"\n【漏洞传播路径】")
            for i, step in enumerate(path):
                prefix = "  "
                if i == 0:
                    icon = "[Source]"
                elif i == len(path) - 1:
                    icon = "[Sink]  "
                else:
                    icon = "[Step]  "
                
                print(f"{prefix}{icon} {step}")
                if i < len(path) - 1:
                    print(f"{prefix}      │")
                    print(f"{prefix}      ▼")
        
        failed = result.get('failed_requests', [])
        if failed:
            print(f"\n【无法获取的信息】")
            for req in failed:
                print(f"  [FAIL] {req}")
        
        guided = result.get('guided_analysis', {})
        if guided:
            print(f"\n【Guided Questions 分析】")
            for key, value in guided.items():
                print(f"  {key}:")
                for line in str(value).split('\n')[:3]:
                    print(f"    {line[:80]}")
        
        if result.get('recommendation'):
            print(f"\n【修复建议】")
            print(f"  {result['recommendation']}")
        
        history = result.get('analysis_history', [])
        if history:
            print(f"\n【分析历史】")
            for record in history:
                print(f"  迭代{record['iteration']}: {record['summary'][:80]}...")
    
    @staticmethod
    def save_analysis_report(result: Dict[str, Any], output_path: str):
        """保存分析报告到文件"""
        import json
        
        with open(output_path, 'w', encoding='utf-8') as f:
            json.dump(result, f, ensure_ascii=False, indent=2)
        
        print(f"\n结果已保存到: {output_path}")
