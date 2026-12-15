const {test}=require('node:test'),assert=require('node:assert/strict'),path=require('node:path'),{spawnSync}=require('node:child_process');
test('执行缓存明确区分编译器、选项和输入边界',()=>{
 const script=`import sys\nsys.path.insert(0, ${JSON.stringify(path.join(__dirname,'../scripts'))})\nfrom execution_cache import cache_key, timestamp\nassert cache_key('code', '-DVALUE=1', '23') != cache_key('code', '-DVALUE=12', '3')\nassert cache_key('code', 'flags', 'stdin', 'g161') != cache_key('code', 'flags', 'stdin', 'clang')\nassert 'T' in timestamp()\nprint('cache boundaries verified')\n`;
 const result=spawnSync('python3',['-c',script],{encoding:'utf8'});assert.equal(result.status,0,result.stderr);assert.match(result.stdout,/verified/);
});
