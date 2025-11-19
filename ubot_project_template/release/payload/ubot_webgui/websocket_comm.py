
import json
import threading
import tornado.websocket


client_connections = []
conn_lock = threading.Lock()

'''Custom class to Handler WebSocket Communication'''
class CameraWebSocketHandler(tornado.websocket.WebSocketHandler):

  def initialize(self, callback):
    '''
      Adding reference to callback function to intimate when 
      a client connects
      @params: callback: function to intimate that a clinet is 
       connected. prototype def callback(CameraSocketHandler).Should not do much work
       callback
      @return: None
    '''
    self.__callback = callback
    return

  #TODO: Should be removed after testing
  def check_origin(self, origin):
    '''
      Needed for cors enable for WebSocket
      @params: origin: origin of the client
      @return: True if okay otherwise False
    '''
    print origin
    return True

  def open(self, *args):
    print 'connect'
    with conn_lock:
      client_connections.append(self)
    if len(client_connections) == 1: # Pass reference when first client is connected
      self.__callback(CameraWebSocketHandler.send_image, CameraWebSocketHandler.send_data)
    return

  @staticmethod
  def send_image(img_data):
    img_data.update({'type': 'cameraUpdate'})
    with conn_lock:
      try:
        _ = [conn.write_message(json.dumps(img_data)) for conn in client_connections]
      except Exception as e:
        print "Socket write error to client"
        conn.close()
	conn.__remove_socket()
	return False
    return True

  @staticmethod
  def send_data(updt_data):
    data = {
            'type': 'indicatorUpdate',
            'data': updt_data
            }
    with conn_lock:
      try:
        _ = [conn.write_message(json.dumps(data)) for conn in client_connections]
      except Exception as e:
        print "Socket write error to client"
        conn.close()
	conn.__remove_socket()
	return False
    return True

  def __remove_socket(self):
    '''
      Removes socket from the internal list
    '''
    try:
      client_connections.remove(self)
    except ValueError:
	print "Already removed from list"
    if len(client_connections) == 0:
      self.__callback(None, None)
    return

  @staticmethod
  def update_client():
    '''
      Send an update request to client to refresh
      settings value
    '''
    with conn_lock:
      dt = {'type': 'settingsUpdate'}
      try:
        _ = [conn.write_message(json.dumps(dt)) for conn in client_connections]
      except Exception as e:
        print "Socket write error to client"
	return False
    return

  def on_message(self, message):
    '''Should not be used for now'''
    print message
    return

  def on_close(self):
    '''
      Remove client from clients list
    '''
    with conn_lock:
      self.__remove_socket()
    return
