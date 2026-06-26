# routes/sys_dict_data_routes.py
from flask import request, jsonify

from apps import DDetBlueprint
from db.services.sys_dict_data_service import SysDictDataService

dict_data_bp = DDetBlueprint('dict_data', __name__, url_prefix='/system/dict/data')


@dict_data_bp.route('/type', methods=['GET'])
def get_dict_data_by_type():
    """根据字典类型获取字典数据列表"""
    try:
        dict_type = request.args.get('dictType', '')
        result = SysDictDataService.get_dicts(dict_type)
        return jsonify(result)
    except Exception as e:
        return jsonify({
            'code': 500,
            'msg': f'获取字典数据失败: {str(e)}',
            'data': []
        })
