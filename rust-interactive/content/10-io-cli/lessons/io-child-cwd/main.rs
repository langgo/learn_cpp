mod managed;
mod fixture;
use std::{fs,io,path::Path,process::Command};
fn demo(root:&Path)->io::Result<()>{
    fs::write(root.join("report.txt"),"parent")?;
    for folder in ["invoice","archive","missing"]{fs::create_dir(root.join(folder))?;}
    fs::write(root.join("invoice/report.txt"),"invoice")?;fs::write(root.join("archive/report.txt"),"archive")?;
    let exe=std::env::current_exe()?;
    for folder in ["invoice","archive","missing"]{
        let output=managed::invoke(Command::new(&exe).arg("report-from-cwd").current_dir(root.join(folder)))?;
        let parent=fs::read_to_string(root.join("report.txt"))?;
        let child=String::from_utf8(output.stdout).unwrap();
        println!("{folder} code={} child={child:?} parent={parent}",output.status.code().expect("normal controlled exit"));
    }
    Ok(())
}
fn main()->std::process::ExitCode{
    if std::env::args().nth(1).as_deref()==Some("report-from-cwd"){
        return match fs::read_to_string("report.txt"){Ok(text)=>{print!("{text}");std::process::ExitCode::SUCCESS},Err(e)=>{eprintln!("{e}");std::process::ExitCode::from(2)}};
    }
    match fixture::run(demo){Ok(())=>std::process::ExitCode::SUCCESS,Err(e)=>{eprintln!("{e}");std::process::ExitCode::FAILURE}}
}
