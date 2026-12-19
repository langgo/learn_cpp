mod fixture;
#[cfg(unix)]
fn demo(root:&std::path::Path)->std::io::Result<()>{
    use std::{fs,io,os::unix::fs::PermissionsExt};
    let path=root.join("script.sh");fs::write(&path,"report")?;
    fs::set_permissions(&path,fs::Permissions::from_mode(0o750))?;
    let saved=fs::metadata(&path)?.permissions();let before=saved.mode()&0o777;
    let result=(||->io::Result<u32>{
        let mut read_only=saved.clone();read_only.set_readonly(true);
        fs::set_permissions(&path,read_only)?;
        Ok(fs::metadata(&path)?.permissions().mode()&0o777)
    })();
    let restored=fs::set_permissions(&path,saved);
    if let Err(e)=&restored{eprintln!("permission restore: {e}");}
    let after=result?;restored?;
    let final_mode=fs::metadata(&path)?.permissions().mode()&0o777;
    println!("permissions={before:o} -> {after:o} -> {final_mode:o}");Ok(())
}
#[cfg(unix)] fn main()->std::io::Result<()>{fixture::run(demo)}
#[cfg(not(unix))] fn main(){println!("requires Unix");}
