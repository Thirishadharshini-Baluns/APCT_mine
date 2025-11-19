
import json
import xml.etree.ElementTree as ET
import tornado.web

_XML_FILENAME = {'sys':'/home/ubilinux/system_configurations.xml',
                 'app': '/home/ubilinux/application_configurations.xml'}


class StaticFileHandlerWithCORS(tornado.web.StaticFileHandler):

  def set_default_headers(self):
    self.set_header("Access-Control-Allow-Origin", "*")


class XmlHandler(tornado.web.RequestHandler):

  '''
    Handler for XML and field updates
    And sends command to applciation to update
    parameter
  '''
  def initialize(self, cmd_hndlr_ref, app_ip, port, update_clnt, check_auth):
    '''
       Called when torndao adds handler to
       application
       @params: cmd_hndlr_ref: CmdSocket class itself.
    '''
    self.__cmd_hndlr = cmd_hndlr_ref
    self.__app_ip = app_ip
    self.__port = port
    self.__update_client = update_clnt
    self._check_auth = check_auth
    return

  def set_default_header(self):
    '''
      Needed for CORS
    '''
    self.set_header("Access-Control-Allow-Origin", "*")

    return

  def options(self):
    return

  def get(self):
    # TODO: Handle Query parameters later
    # to give only one parameter or few parameter based on
    # query
    global _XML_FILENAME

    params = self.request.query.split('=')
    if len(params) < 1:
      return

    if params[0] == 'getXML':
      self.add_header('Content-Type', 'text/xml')
      try:
        config = params[1] if len(params) > 1 else 'sys'
        fp = open(_XML_FILENAME[config], 'r')
        root_element = ET.fromstring(fp.read())
        self.write(ET.tostring(root_element, encoding='utf-8'))
      except IOError:
        print "File not found: {}".format(_XML_FILENAME[config])
        self.write_error(500)
      except Exception:
       print 'File Parsing error'
       self.write_error(500)
    else:
      self.write_error(404)
    return

  def post(self):
    '''
      Handles POST request to update commands to camera
      Will be cmd_hndlr_ref to create CmdSocket objecing to set command
    '''

    single_shot = False
    pyld_raw = self.request.body
    try:
      pyld_dict = json.loads(pyld_raw)
      cmds = pyld_dict['data']
      if len(cmds) == 0:
        raise ValueError
      cmd_cnctn = self.__cmd_hndlr(self.__app_ip, self.__port)
      if not cmd_cnctn.connect():
        raise ValueError
    except Exception:  # KeyError & ValueError
      self.write_error(404)
      return

    # TODO: Temp Fix. Ask Selva to fix it. Single command being sent 
    # as dict instead of list of length 1
    if type(cmds) == dict:
      cmds = list([cmds])

    no_cmds = len(cmds)
    if no_cmds == 1:
      stts = cmd_cnctn.send_sngl_cmd(cmds[0]['cmd_id'], cmds[0]['subcmd_id'],
                                     cmds[0]['type'], cmds[0]['value'], True)
    else:
      if single_shot:
        stts = cmd_cnctn.send_mltpl_cmd(cmds)
      else:
        for idx, cmd in enumerate(cmds):
          stts = cmd_cnctn.send_sngl_cmd(cmd['cmd_id'], cmd['subcmd_id'],
                  cmd['type'], cmd['value'], (idx + 1) == no_cmds)
    if stts:
      self.__update_client() 
    cmd_cnctn.close_connection()
    return
