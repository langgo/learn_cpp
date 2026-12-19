use std::{io,process::{Child,Command,Output,Stdio},time::{Duration,Instant}};
// 只用于本课有限、已审读的子程序；等待期间输出总量小于管道容量。
pub fn finish(mut child:Child)->io::Result<Output>{
    let start=Instant::now();
    loop{
        match child.try_wait(){
            Ok(Some(_))=>return child.wait_with_output(),
            Ok(None) if start.elapsed()<Duration::from_millis(750)=>std::thread::sleep(Duration::from_millis(1)),
            Ok(None)=>{
                let killed=child.kill();let waited=child.wait();
                if let Err(e)=&waited{eprintln!("child cleanup wait: {e}");}
                killed?;waited?;
                return Err(io::Error::new(io::ErrorKind::TimedOut,"controlled child exceeded deadline"));
            }
            Err(error)=>{
                let killed=child.kill();let waited=child.wait();
                if let Err(e)=killed{eprintln!("child cleanup kill: {e}");}
                if let Err(e)=waited{eprintln!("child cleanup wait: {e}");}
                return Err(error);
            }
        }
    }
}
pub fn invoke(command:&mut Command)->io::Result<Output>{
    command.stdin(Stdio::null()).stdout(Stdio::piped()).stderr(Stdio::piped());
    finish(command.spawn()?)
}
// 错误路径也尝试终止并回收；不能用drop代替wait。
pub fn cancel(mut child:Child)->io::Result<Output>{
    let killed=child.kill();
    let output=child.wait_with_output();
    if let Err(e)=&output{eprintln!("child cleanup wait: {e}");}
    killed?;output
}
