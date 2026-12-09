package playground

import spinal.core._
import spinal.core.sim._
import scala.reflect.runtime.universe

object Config {
  val build_dir: String = sys.env.getOrElse("BUILD_DIR", ".")
  val sim_dir:   String = sys.env.getOrElse("SPINAL_SIM_DIR", "./simulations")

  def spinal = SpinalConfig(
    targetDirectory = build_dir,
    defaultConfigForClockDomains = ClockDomainConfig(
      resetActiveLevel = HIGH
    ),
    onlyStdLogicVectorAtTopLevelIo = false,
    anonymSignalPrefix            = "_zz",
    genLineComments               = true,
    headerWithDate                = true,
    headerWithRepoHash            = true,
    withTimescale                 = true
  )

  def sim = SimConfig
    .withConfig(spinal)
    .withFstWave
    .workspacePath(sim_dir)
}

object SpinalToVerilog extends App {
  val fullName = sys.env.getOrElse("SPINAL_TOPNAME", {
    System.err.println("[Error] Missing env var SPINAL_TOPNAME")
    sys.exit(1)
  })

  println(s"[Info] Generating Verilog for: $fullName")

  val mirror = universe.runtimeMirror(getClass.getClassLoader)
  try {
    val module      = mirror.reflectModule(mirror.staticModule(fullName)).instance
    val applyMethod = module.getClass.getMethods
      .find(_.getName == "apply")
      .getOrElse {
        System.err.println(s"[Error] $fullName has no apply() method")
        sys.exit(1)
      }
    Config.spinal.generateVerilog(applyMethod.invoke(module).asInstanceOf[Component])
    println(s"[Info] Done.")
  } catch {
    case _: ScalaReflectionException =>
      System.err.println(s"[Error] Module not found: $fullName")
      sys.exit(1)
    case e: Exception =>
      System.err.println(s"[Error] Failed to generate HDL for '$fullName': ${e.getMessage}")
      sys.exit(1)
  }
}

// object SpinalToVhdl extends App {
//   Config.spinal.generateVhdl(Top())
// }
