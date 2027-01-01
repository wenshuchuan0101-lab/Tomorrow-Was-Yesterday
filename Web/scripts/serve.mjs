import {createServer} from 'node:http';
import {readFile} from 'node:fs/promises';
import {extname,resolve} from 'node:path';
import {fileURLToPath} from 'node:url';
const out=resolve(fileURLToPath(new URL('..',import.meta.url)),process.argv.includes('--dev')?'out':'dist');
const mime={'.js':'text/javascript','.html':'text/html; charset=utf-8','.css':'text/css','.json':'application/json','.wasm':'application/wasm','.png':'image/png','.webp':'image/webp','.jpg':'image/jpeg','.mp3':'audio/mpeg','.bin':'application/octet-stream'};
const port=Number(process.env.PORT||4173),prefix='/Tomorrow-Was-Yesterday/';
createServer(async(req,res)=>{
 let path=new URL(req.url,'http://localhost').pathname;
 if(path.startsWith(prefix))path=path.substring(prefix.length-1);
 if(path==='/')path='/index.html';
 if(!/^\/(a\/)?[\w.-]+$/.test(path)||path.includes('..'))return res.writeHead(404).end();
 try{const bytes=await readFile(out+path);res.writeHead(200,{'Content-Type':mime[extname(path)]||'text/plain','Content-Length':bytes.length,'Cache-Control':'no-store'});res.end(bytes);}
 catch(e){res.writeHead(404).end();}
}).listen(port,'127.0.0.1',()=>console.log('http://127.0.0.1:'+port+prefix));
