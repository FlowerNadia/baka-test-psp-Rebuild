using System;
using oMPSComposer;

internal static class Program
{
    public static int Main(string[] args)
    {
        try
        {
            if (args.Length != 3)
                throw new ArgumentException("Expected: video.264 original-audio.wav output.mps");
            MpsMuxer.Mux(args[0], AtracReader.Open(args[1]), args[2]);
            return 0;
        }
        catch (Exception error)
        {
            Console.Error.WriteLine(error.Message);
            return 1;
        }
    }
}
