// Explicit manual publication. No token file, force push or CI service.
import {execFileSync} from 'node:child_process';
import {fileURLToPath} from 'node:url';
import {readFileSync} from 'node:fs';
const root=fileURLToPath(new URL('../..',import.meta.url));
process.chdir(root);
function git(...args){
 return execFileSync('git',args,{encoding:'utf8',stdio:['ignore','pipe','inherit']}).trim();
}
function check(cond,text){if(!cond)throw Error(text)}
check(git('branch','--show-current')==='main','请先切换到 main');
check(!git('status','--porcelain','--','Web'),'请先提交 Web 目录的全部改动');
execFileSync(process.execPath,['Web/scripts/check.mjs'],{stdio:'inherit'});
const head=git('rev-parse','HEAD');
const remote=git('ls-remote','--heads','origin','refs/heads/main','refs/heads/gh-pages');
const lookup=key=>remote.split('\n').find(row=>row.endsWith('refs/heads/'+key))?.split(/\s+/)[0];
check(lookup('main')===head,'main 与远程不一致，请先推送当前 main');
const tree=git('rev-parse','HEAD:Web/dist');
const manifest=JSON.parse(readFileSync('Web/dist/version.json','utf8'));
const paths=[...Object.keys(manifest.files),'version.json','.nojekyll'];
const stored=new Map(git('ls-tree','-r',tree).split('\n').map(row=>{
 const [stat,path]=row.split('\t');
 check(stat.startsWith('100644 blob '),'发布目录只能包含普通文件');
 return [path,stat.split(' ')[2]];
}));
check(stored.size===paths.length,'发布目录的 Git 文件数不匹配');
const hashes=git('hash-object','--no-filters',...paths.map(p=>'Web/dist/'+p)).split('\n');
for(const [i,file] of paths.entries()){
 check(hashes[i]&&hashes[i]===stored.get(file),'Git 中的文件与本地发布版不一致 '+file);
}
const parent=lookup('gh-pages'),options=[];
let current=false;
if(parent){
 git('fetch','--no-tags','origin','refs/heads/gh-pages');
 check(git('rev-parse','FETCH_HEAD')===parent,'发布分支已变更，请重试');
 check(git('ls-tree','--name-only',parent).split('\n').sort().join('|')==='.nojekyll|a|index.html|licenses.txt|version.json','发布分支包含其他文件，请检查后再发布');
 current=git('rev-parse',parent+'^{tree}')===tree;
 options.push('-p',parent);
}
if(!current){
 const id=git('commit-tree',tree,...options,'-m','实习生007 · Web '+manifest.version+' · main '+head.slice(0,10));
 git('push','origin',id+':refs/heads/gh-pages');
 check(git('ls-remote','--heads','origin','refs/heads/gh-pages').startsWith(id),'请重新检查 gh-pages 分支');
 console.log('已提交网页发布版',id);
}else console.log('当前版本已经在发布分支上');
console.log('https://wenshuchuan0101-lab.github.io/Tomorrow-Was-Yesterday/');
