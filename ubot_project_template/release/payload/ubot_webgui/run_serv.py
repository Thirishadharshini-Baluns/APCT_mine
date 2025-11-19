
import os
import time
import base64
import json
import threading
from functools import partial
import time

import sys
sys.path.append(os.path.join(os.path.split(os.path.abspath(__file__))[0], 'vendor_tools'))

import tornado
import tornado.web
import cgi

import xml_handler as xh
import app_comm as ac
import websocket_comm as wc


_CRED_FILE = 'users.json'
_ORIG_USERS = {}
_USER_CREDS = {}
_RESULTS_DIR = '/home/ubilinux/results'
_INPUTS_DIR = '/home/ubilinux/config_files'
_LOGO_DIR = 'dist/assets/Images'


def check_user_auth(token):
  '''
    Checks token sent from Client
  '''
  is_success = False
  if token in _USER_CREDS:
    if time.time() < _USER_CREDS[token]['exp']:
      is_success = True
      user = _USER_CREDS[token]['username']
    else:
      del _USER_CREDS[token]
  if not is_success:
    raise KeyError

  print 'Authenticated'
  return user


def check_user_creds(user_name, pass_word):
  '''
    Checks user in database & authenticates
  '''
  global _ORIG_USERS
  is_success, token, is_found = False, '', False
  for cred in _USER_CREDS:
    is_found = _USER_CREDS[cred]['username'] == user_name
    if is_found:
      token = cred
      is_success = True
      print 'already logged: ' + token
      break

  if not is_found:
    if user_name in _ORIG_USERS:
      if _ORIG_USERS[user_name] == pass_word:
        is_success = True
        token = ''

  return is_success, token


def change_password(user_name, old_pwd, new_pwd):
  '''
    Changes user password
  '''
  global _ORIG_USERS

  if _ORIG_USERS[user_name] == old_pwd:
     _ORIG_USERS[user_name] = new_pwd
     with open(_CRED_FILE, 'w') as fp:
       json.dump(_ORIG_USERS, fp)
  else:
    raise KeyError
  return


def reset_password(pwd, user_name):
  '''
    Resets user password
  '''
  global _ORIG_USERS
  psswds = {
            'developer': 'developer',
            'supervisor': 'supervisor'
           }
  if pwd == 'solnuera':
    if user_name == '':
      _ORIG_USERS = psswds
    else:
      _ORIG_USERS[user_name] = psswds[user_name]
    with open(_CRED_FILE, 'w') as fp:
      json.dump(_ORIG_USERS, fp)
  else:
    raise KeyError

  return


def generate_token(user):
  '''
    Generates some token to user & keeps track of it
  '''
  global _USER_CREDS
  sm_tkn = base64.b64encode(os.urandom(50)).decode('ascii')
  _USER_CREDS.update({sm_tkn: {
        'username': user,
        'exp': int(time.time() + (24 * 60 * 60))
      }
    }
  )
  return sm_tkn


def remove_user_token(token):
  '''
  Removes user token from local
  '''
  del _USER_CREDS[token]
  return True


class UserHandler(tornado.web.RequestHandler):

  def check_origin(self, origin):
    '''
      Needed for cors enable for WebSocket
      @params: origin: origin of the client
      @return: True if okay otherwise False
    '''
    print 'origin'
    return True

  def options(self):
    # import ipdb; ipdb.set_trace()
    print 'test'
    return

  def get(self):
    global _ORIG_USERS
    if self.request.path == '/getUsers':
      with open(_CRED_FILE, 'r') as fp:
        users = json.load(fp)
        self.write(json.dumps(users.keys()))
        _ORIG_USERS.update(users)
    return

  def post(self):

    global _USER_CREDS
    # import ipdb; ipdb.set_trace()
    if self.request.path == '/login':

      try:
        token = self.request.headers.get('Token')
        user_name = check_user_auth(token)
        self.write(json.dumps({'user_name': user_name}))
        return
      except Exception as err:
        print err.message
        print 'Cookie not present try loggin in'

      # Parse user details
      try:
        data = json.loads(self.request.body)['data']
        user_name, pass_word = data['username'], data['password']
      except:
        print 'Invalid format of username/password'
        self.send_error(404)
        return

      is_success, token = check_user_creds(user_name, pass_word)
      if not is_success:
        self.send_error(404)
      else:
        print 'Login Success'

        if token == '':
          token = generate_token(user_name)
          _USER_CREDS[token] = {
                               'username': user_name,
                               'exp': time.time() + (24*60*60)
                              }
          print 'Generate Token: ' + token
        self.write(json.dumps({'token': token}))
    elif self.request.path == '/changePassword':
      try:
        data = json.loads(self.request.body)['data']
        user_name, pass_word = data['username'], data['password']
        new_password = data['newpassword']
        token = self.request.headers.get('Token')
        check_user_auth(token)
        change_password(user_name, pass_word, new_password)
      except Exception as err:
        print err.message
        self.send_error(404)
    elif self.request.path == '/resetPassword':
      try:
        data = json.loads(self.request.body)['data']
        master_pwd = data['password']
        user_name = ''
        if 'username' in data:
          user_name = data['username']
        reset_password(master_pwd, user_name)
      except:
        self.send_error(404)

    return

  def delete(self):
    '''
      Removes user token
    '''
    try:
      token = self.request.headers.get('Token')
      is_success = remove_user_token(token)
    except KeyError as err:
      print err.message
      is_success = False

    if not is_success:
      self.send_error(404)

    return


class AuthStaticFileHandler(tornado.web.StaticFileHandler):
  '''
    Checks authenicated token in all requests
  '''
  def get(self):
    '''
      Check Cookie before serving
    '''
    try:
      token = self.request.headers.get('Token')
      check_user_auth(token)
    except:
      self.send_error(401)
      return

    return super(tornado.web.StaticFileHandler, self).get(self)


class InputsFileHandler(tornado.web.RequestHandler):

  def check_origin(self, origin):
    '''
      Needed for cors enable for WebSocket
      @params: origin: origin of the client
      @return: True if okay otherwise False
    '''
    return True

  def options(self):
    return

  def get(self):
    self.write_error(405)
    return

  def post(self):

    form_dict, save_path = {}, _INPUTS_DIR
    if self.request.path == '/uploadLogo':
      save_path = os.path.join(os.path.split(os.path.abspath(__file__))[0], _LOGO_DIR)
      _, pdict = cgi.parse_headers(self.request.headers['content-type'])
      tornado.httputil.parse_multipart_form_data(pdict['boundary'],
              self.request.body, form_dict, self.request.files)

    keys, file_name = self.request.files.keys(), ""
    for key in keys:
      key_content = self.request.files[key]
      for file_dict in key_content:
        file_name = file_dict['filename']
        file_content = file_dict['body']
        with open(os.path.join(save_path, file_name), 'w') as fp:
          fp.write(file_content)

    if self.request.path == '/uploadLogo':
      with open('dist/assets/config.json', 'r') as fp:
        cur_content = json.load(fp)

      with open('dist/assets/config.json', 'w') as fp:
        img_path = os.path.join(_LOGO_DIR, file_name) if file_name != "" else ""
        cur_content['logo']['current'] = img_path
        cur_content['showLogo'] = int(form_dict['status'][0])
        json.dump(cur_content, fp)

    self.write(json.dumps({'status': True}))
    return


class FilesHandler(tornado.web.RequestHandler):

  def get(self):
    files = []
    if self.request.path == '/getResults':
      path = _RESULTS_DIR
    elif self.request.path == '/getInputs':
      path = _INPUTS_DIR

    for _, _, file_names in os.walk(path):
      files = [f for f in file_names if f[0] != '.']
    self.write(json.dumps({'files': files}))

    return


class Application(object):

  def __init__(self, app_ip='localhost', cmd_port=7893, img_port=7891, 
          data_port=7892):
    '''
      Initialization with camera ip
      @params: app_ip: ip address of camera.Ideally should be localhost
    '''
    self.__img_sckt, self.__tornado_app = None, None
    self.__app_ip, self.__data_port = app_ip, data_port
    self.__cmd_port, self.__img_port = cmd_port, img_port
    self.__ws_send_img, self.__ws_send_data = None, None
    self.__trnd_ref, self.__trnd_thrd = None, None
    return

  @staticmethod
  def _websck_cb(app_ref, img_func, data_func):
    '''
      Callback from WebSocket class when a client is connected
      @params: img_func: Function pointer to send_image static method to send
               image to all clients connected
      @params: data_func: Function pointer to send_data static method to send
               data update to all clients connected
      @return: None
    '''
    print 'WEB SCKT: connected'
    app_ref.__ws_send_img = img_func
    app_ref.__ws_send_data = data_func
    return

  @staticmethod
  def _img_cb(ref, img_data):
    '''
      Callback from img server. Send image to WebSocket client
      @params: img_data: {'w':w, 'h':h, 'img': <img_as_bytearray>}
    '''
    if ref.__ws_send_img:
      img_data['data'] = "data:image/jpeg;base64," + base64.encodestring(img_data['img'])
      del img_data['img']
      is_success = ref.__ws_send_img(img_data)
      if not is_success:
        print 'Image sending failed to client'
    return

  @staticmethod
  def _data_cb(ref, updt_data):
    '''
      Callback from Data server. Send updated data to WebSocket client
      @params: updt_data: {'cmd': int, 'subcmd': int, 'value': int/str}
    '''
    if ref.__ws_send_data:
      is_success = ref.__ws_send_data(updt_data)
      if not is_success:
        print 'Data sending failed to client'
      

  def create_application(self, server_port=80, is_strt_img=True):
    '''
      Create application context. Tornado, img_srvr, web socket
      and cmd server client
      @params: server_port: port to start static file server
      @params: is_strt_img: Start image server connection to camera
    '''
    self.__tornado_app = tornado.web.Application([
        (r'/websocket', wc.CameraWebSocketHandler, {'callback': partial(Application._websck_cb, self)}),
        (r'/xml', xh.XmlHandler, {'cmd_hndlr_ref': ac.CmdSocket, 'app_ip': self.__app_ip, 'port': self.__cmd_port,
            'update_clnt': wc.CameraWebSocketHandler.update_client, 'check_auth': check_user_auth}),
        (r'/getUsers', UserHandler),
        (r'/login', UserHandler),
        (r'/logout', UserHandler),
        (r'/changePassword', UserHandler),
        (r'/resetPassword', UserHandler),
        (r'/getResults/(.*)', tornado.web.StaticFileHandler, {'path': _RESULTS_DIR}),
        (r'/getInputs/(.*)', tornado.web.StaticFileHandler , {'path': _INPUTS_DIR}),
        (r'/getResults|/getInputs', FilesHandler),
        (r'/uploadInputs|/uploadLogo', InputsFileHandler),
        (r'/((?:css|js|assets|fonts)/(.*))', tornado.web.StaticFileHandler,
            {'path': os.path.split(__file__)[0] + 'dist'}),
        ('/()', tornado.web.StaticFileHandler, {'path': os.path.split(__file__)[0] + 'dist',
            'default_filename': 'index.html'}),
        (r'/(.*)', tornado.web.StaticFileHandler, {'path': os.path.split(__file__)[0] + 'dist'})
        ], **{
            'cookie_secret': 'guna_is_my_name'
        })
    self.__tornado_app.listen(server_port)
    if is_strt_img:
      self.__img_sckt = ac.ImageSocket(self.__app_ip, self.__img_port)
      self.__img_sckt.register_img_cb(partial(Application._img_cb, self))
      self.__data_sckt = ac.DataSocket(self.__app_ip, self.__data_port)
      self.__data_sckt.register_data_cb(partial(Application._data_cb, self))
    return

  def start_application(self):
    '''
      Starts Webserver, Image server
    '''
    self.__trnd_ref = tornado.ioloop.IOLoop().instance()
    self.__trnd_thrd = threading.Thread(target=self.__trnd_ref.start)
    self.__trnd_thrd.daemon = True
    self.__trnd_thrd.start()
    self.__img_sckt.start_img_rcv()
    self.__data_sckt.start_data_rcv()
    return

  def monitor_application(self, timeout=0.5, display_interval=5):
    '''
      Handles any connection failure in between. Runs in infinite loop
      @params: timeout in s for loop time
      @return: None
    '''
    drtry_cnt, irtry_cnt = 0, 0
    # TODO: Any functionalities needed?
    while True:
      if not self.__img_sckt.check_status():
        irtry_cnt = irtry_cnt + 1
        if self.__ws_send_img:
          self.__img_sckt.close_connection()
          if ((irtry_cnt + 1) % display_interval) == 0:
            print "Image server trying to reconnect"
            status = self.__img_sckt.start_img_rcv(True)
          else:
            status = self.__img_sckt.start_img_rcv(False)
          if status:
            irtry_cnt = 0
      
      if not self.__data_sckt.check_status():
        drtry_cnt = drtry_cnt + 1
        if self.__ws_send_data:
          self.__data_sckt.close_connection()
          if ((drtry_cnt + 1) % display_interval) == 0:
            print "Data server trying to reconnect"
            status = self.__data_sckt.start_data_rcv(True)
          else:
            status = self.__data_sckt.start_data_rcv(False)
          if status:
            drtry_cnt = 0
      
      if self.__ws_send_data is None:
        self.__data_sckt.close_connection()

      if self.__ws_send_img is None:
        self.__img_sckt.close_connection()
      time.sleep(timeout)

    return

  def stop_application(self):
    '''
      Stops all threads related to Web, Websocket, img server
    '''
    self.__img_sckt.stop_img_rcv()
    self.__data_sckt.stop_data_rcv()
    while self.__img_sckt.check_status():
      print 'Trying to stop'
      time.sleep(0.25)  # Loop untill thread closes safely
    
    while self.__data_sckt.check_status():
      print 'Trying to stop'
      time.sleep(0.25)  # Loop untill thread closes safely
    
    self.__trnd_ref.stop()
    while self.__trnd_thrd.is_alive():
      time.sleep(0.25)
    return True


app = Application(app_ip='0.0.0.0')
app.create_application()
app.start_application()

while True:
  try:
    app.monitor_application()
  except KeyboardInterrupt:
    print "Catching Keyboard interrupt & closing server"
    app.stop_application()
    break
  except Exception as err:
    print err
    app.stop_application()
    break
