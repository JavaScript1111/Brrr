"""Host-side checks for the single-command internet terminal."""
import http.server
import pathlib
import shutil
import subprocess
import tempfile
import threading
import unittest


class Handler(http.server.BaseHTTPRequestHandler):
    def do_GET(self):
        self.send_response(200)
        self.end_headers()
        self.wfile.write(b"internet-terminal-test\n")

    def log_message(self, *args):
        pass


class InternetTerminalTest(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.temp = tempfile.TemporaryDirectory()
        cls.binary = str(pathlib.Path(cls.temp.name) / "brsh")
        curl = shutil.which("curl")
        if curl is None:
            raise RuntimeError("curl is required for the terminal test")
        source = pathlib.Path(__file__).with_name("brsh.c")
        subprocess.run(["cc", "-std=c11", "-Wall", "-Wextra", "-Werror",
                        f'-DBRSH_CURL="{curl}"', str(source), "-o", cls.binary],
                       check=True)
        cls.server = http.server.HTTPServer(("127.0.0.1", 0), Handler)
        cls.thread = threading.Thread(target=cls.server.serve_forever, daemon=True)
        cls.thread.start()

    @classmethod
    def tearDownClass(cls):
        cls.server.shutdown()
        cls.thread.join()
        cls.server.server_close()
        cls.temp.cleanup()

    def test_get_url_and_reject_other_commands(self):
        port = self.server.server_port
        commands = (f"get http://127.0.0.1:{port}/\n"
                    "get file:///etc/passwd\n"
                    "echo not-a-command\n"
                    f"get http://127.0.0.1:{port}/ extra\n")
        result = subprocess.run([self.binary], input=commands, text=True,
                                capture_output=True, timeout=10, check=True)
        self.assertEqual(result.stdout, "internet-terminal-test\n")
        self.assertEqual(result.stderr.count("Usage: get"), 3)


if __name__ == "__main__":
    unittest.main()
