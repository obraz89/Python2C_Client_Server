# app.py
from flask import Flask, request, jsonify
from mymodel import MyModel

app = Flask(__name__)
model = MyModel(name="Model inside Docker")

@app.route('/predict', methods=['POST'])
def predict():
    data = request.get_json()['data']
    result = model.predict(data)
    return jsonify({'result': result})

@app.route('/load_data', methods=['POST'])
def load_data_endpoint():
    filename = request.get_json()['filename']
    data = model.load_data(filename)
    if data is None:
        return jsonify({'error': 'File not found'}), 404
    return jsonify({'data': data})


if __name__ == '__main__':
    app.run(debug=True, host='0.0.0.0', port=5000)
